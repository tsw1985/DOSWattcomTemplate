/*
 * DIALOGS.H - Simple dialog boxes in the middle of the screen.
 * They draw on top of what is in the screen buffer; call
 * panels_draw_everything() first to have the current view behind them.
 */
#ifndef DIALOGS_H
#define DIALOGS_H

/* Answers of dialog_ask_yes_no() */
#define DIALOG_CANCEL 0
#define DIALOG_YES    1
#define DIALOG_NO     2

int  dialog_ask_yes_no(char *question);

/* Edit a line of text. Returns 1 for Enter, 0 for Escape.
   With select_all the starting text is selected: typing replaces it,
   like in Windows. */
int  dialog_input(char *title, char *buffer, int max_length, int select_all);

/* Show some lines of text (NULL ends the list) and wait for a key.
   With two lists, the second one is shown as a right column. */
void dialog_show_text(char *title, char **left_lines, char **right_lines);

#endif
