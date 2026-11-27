/*
 * TEXT.C - Small helpers for text strings.
 */
#include <string.h>
#include <ctype.h>
#include "text/text.h"

int text_is_word_character(int character)
{
    if (character >= 'a' && character <= 'z') return 1;
    if (character >= 'A' && character <= 'Z') return 1;
    if (character >= '0' && character <= '9') return 1;
    if (character == '_') return 1;
    return 0;
}

char *text_trim(char *text)
{
    int length;

    while (*text == ' ' || *text == '\t') text++;
    length = strlen(text);
    while (length > 0 && isspace((unsigned char)text[length - 1])) {
        text[length - 1] = 0;
        length--;
    }
    return text;
}

void text_add_backslash(char *path)
{
    int length = strlen(path);

    if (length > 0 && path[length - 1] != '\\') {
        strcat(path, "\\");
    }
}
