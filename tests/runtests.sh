#!/bin/sh
# RUNTESTS.SH - (Linux only) Checks the program without DOS:
#   1. every .C file compiles as strict C89 with no warnings
#   2. the whole program links (no missing functions)
#   3. the tests in TESTS\*TEST.C pass (with AddressSanitizer: also
#      no memory errors)
#   4. TOOLS\FILELIST.C writes a correct OBJECTS.MK
#
# Run it from the project folder:   sh tests/runtests.sh
# The real build is still: wmake, in DOS, with Watcom 11.
#
# To add a test: write TESTS\NAMETEST.C with a main() that returns 0
# when everything is right. It is linked with every file of UTILS and
# SRC except MAIN.C, PANELS and the parts that need real DOS (screen,
# keyboard, mouse, input): add fake versions in TESTS\STUBS if needed.

cd "$(dirname "$0")/.." || exit 1
WORK=$(mktemp -d)
FLAGS="-std=c89 -pedantic -Wall -Wextra -Itests/stubs -Iheader -Iutils -include tests/stubs/watcom.h"
PROBLEMS=0

echo "== 1. Compile every file"
for FILE in main.c $(find src utils tools -name '*.c' | sort); do
    OUTPUT=$(gcc $FLAGS -fsyntax-only "$FILE" 2>&1)
    if [ -n "$OUTPUT" ]; then
        echo "$OUTPUT"
        PROBLEMS=1
    fi
done
[ $PROBLEMS = 0 ] && echo "ok"

echo "== 2. Link the whole program"
gcc $FLAGS -w main.c $(find src utils -name '*.c') tests/stubs/watcom.c \
    -o "$WORK/program" && echo "ok" || PROBLEMS=1

echo "== 3. Tests"
for TEST in tests/*test.c; do
    NAME=$(basename "$TEST" .c)
    case "$NAME" in
        texttest) FILES="utils/text/text.c" ;;
        *)        FILES="$TESTFILES" ;;
    esac
    if gcc $FLAGS -w -g -fsanitize=address,undefined "$TEST" $FILES \
           tests/stubs/watcom.c -o "$WORK/$NAME"; then
        # Keep the output in a file: with a pipe (| tail) the exit code
        # of the test would be lost, and a crash would look like "ok"
        (cd "$WORK" && ./"$NAME" > "$NAME.txt" 2>&1)
        STATUS=$?
        if [ $STATUS = 0 ]; then
            tail -1 "$WORK/$NAME.txt"
        else
            cat "$WORK/$NAME.txt"
            echo "$NAME FAILED (exit code $STATUS)"
            PROBLEMS=1
        fi
    else
        PROBLEMS=1
    fi
done

echo "== 4. File list for the MAKEFILE"
mkdir -p "$WORK/project"
cp -r main.c src utils "$WORK/project/"
gcc $FLAGS -w tools/filelist.c tests/stubs/watcom.c -o "$WORK/project/filelist" &&
    (cd "$WORK/project" && ./filelist) || PROBLEMS=1

rm -rf "$WORK"
if [ $PROBLEMS = 0 ]; then echo "== ALL OK"; else echo "== SOME TESTS FAILED"; fi
exit $PROBLEMS
