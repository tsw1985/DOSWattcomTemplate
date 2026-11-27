/*
 * TEXTTEST.C - (Linux tests only) Tests of UTILS\TEXT.
 * An example of how to write a test: call the functions, compare the
 * results with what they should be, count the failures.
 * Run it with tests/runtests.sh
 */
#include <stdio.h>
#include <string.h>
#include "text/text.h"

static int failures = 0;

static void expect_text(const char *test_name, const char *wanted,
                        const char *got)
{
    if (strcmp(wanted, got) != 0) {
        printf("FAIL %s: wanted [%s], got [%s]\n", test_name, wanted, got);
        failures++;
    }
}

static void expect_number(const char *test_name, int wanted, int got)
{
    if (wanted != got) {
        printf("FAIL %s: wanted %d, got %d\n", test_name, wanted, got);
        failures++;
    }
}

int main(void)
{
    char buffer[64];

    strcpy(buffer, "  hello \r\n");
    expect_text("trim removes spaces and line ends", "hello",
                text_trim(buffer));

    strcpy(buffer, "C:\\SRC");
    text_add_backslash(buffer);
    expect_text("add a backslash", "C:\\SRC\\", buffer);
    text_add_backslash(buffer);
    expect_text("do not add a second backslash", "C:\\SRC\\", buffer);

    expect_number("a letter is a word character", 1, text_is_word_character('a'));
    expect_number("'_' is a word character", 1, text_is_word_character('_'));
    expect_number("a space is not", 0, text_is_word_character(' '));

    printf("%s: %d failure(s)\n", failures ? "TEXTTEST FAILED" : "TEXTTEST OK",
           failures);
    return failures != 0;
}
