/*
 * STATUS.C - The status bar on the last row of the screen.
 */
#include <stdio.h>
#include <string.h>
#include "common/colors.h"
#include "screen/screen.h"
#include "status/status.h"

static char message_text[128] = "";
static char right_text[40] = "";

void status_bar_set_message(char *message)
{
    strncpy(message_text, message, sizeof(message_text) - 1);
    message_text[sizeof(message_text) - 1] = 0;
}

void status_bar_set_right_text(char *text)
{
    strncpy(right_text, text, sizeof(right_text) - 1);
    right_text[sizeof(right_text) - 1] = 0;
}

void status_bar_draw(void)
{
    int y = screen_height - 1;
    int right_length = strlen(right_text);

    screen_fill(0, y, screen_width, 1, ' ', COLOR_STATUS_BAR);
    screen_put_text_padded(1, y, message_text,
                           screen_width - right_length - 2, COLOR_STATUS_BAR);
    screen_put_text(screen_width - right_length, y, right_text,
                    COLOR_STATUS_BAR);
}

void status_bar_show_now(char *message)
{
    status_bar_set_message(message);
    status_bar_draw();
    screen_update();
}
