/*
 * TEXT.H - Small helpers for text strings
 */
#ifndef TEXT_H
#define TEXT_H

/* Letters, digits and '_': the characters of a C name */
int   text_is_word_character(int character);

/* Remove spaces, tabs and end of line characters at both ends.
   Changes the string and returns a pointer to its first character. */
char *text_trim(char *text);

/* Add a '\' at the end of a folder path if it does not have one */
void  text_add_backslash(char *path);

#endif
