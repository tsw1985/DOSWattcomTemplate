/*
 * STATUS.H - The status bar on the last row: a message on the left
 * and a short text on the right (for example "Line 3").
 */
#ifndef STATUS_H
#define STATUS_H

void status_bar_set_message(char *message);
void status_bar_set_right_text(char *text);
void status_bar_draw(void);

/* Set the message and show it at once (before a slow operation) */
void status_bar_show_now(char *message);

#endif
