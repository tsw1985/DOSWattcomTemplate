/*
 * PANELS.C - Places the panels on the screen, draws them, and gives
 * each key or mouse action to the menu or to the right panel.
 *
 * The template has one example panel: a list of lines where Up/Down
 * (or a click) choose a line. Replace it with the panels of the
 * project, each one in its own folder.
 *
 *   File  Options  Help                                <- top menu
 *   +--------------------------------------------------+
 *   | Main panel                                       |
 *   |                                                  |
 *   +--------------------------------------------------+
 *   status bar
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common/app.h"
#include "common/colors.h"
#include "screen/screen.h"
#include "keyboard/keys.h"
#include "input/input.h"
#include "topmenu/topmenu.h"
#include "status/status.h"
#include "panels/panels.h"

static rectangle_t main_frame;

/* The example list */
static char *example_lines[] = {
    "Welcome to " APP_NAME " " APP_VERSION,
    "",
    "This is the project template. Up and Down choose a line,",
    "F10 or Alt+letter open the menus, F1 shows the keys,",
    "F4 opens the settings, Alt+X exits.",
    "",
    "Replace this panel with the real ones of your program.",
    NULL
};
static int selected_line = 0;

static int example_line_count(void)
{
    int count = 0;

    while (example_lines[count] != NULL) count++;
    return count;
}

/* ------------------------------------------------------------------
 * Layout and drawing
 * ------------------------------------------------------------------ */

static void place_panels(void)
{
    /* Rows: menu bar + the panel + status bar */
    main_frame.x = 0;
    main_frame.y = 1;
    main_frame.width = screen_width;
    main_frame.height = screen_height - 2;
}

static void draw_main_panel(rectangle_t *area)
{
    int row;
    unsigned char color;

    for (row = 0; row < area->height; row++) {
        color = COLOR_TEXT;
        if (row == selected_line) color = COLOR_SELECTED;
        if (row < example_line_count()) {
            screen_put_text_padded(area->x, area->y + row,
                                   example_lines[row], area->width, color);
        } else {
            screen_put_text_padded(area->x, area->y + row, "",
                                   area->width, COLOR_TEXT);
        }
    }
}

void panels_draw_everything(void)
{
    rectangle_t inside;
    char right_text[20];

    place_panels();
    topmenu_draw();
    screen_set_cursor(-1, -1);          /* no blinking cursor */

    screen_draw_frame(&main_frame, 1, COLOR_FRAME_FOCUSED, " MAIN ",
                      COLOR_TITLE_FOCUSED);
    rectangle_inside_frame(&main_frame, &inside);
    draw_main_panel(&inside);

    sprintf(right_text, "Line %d ", selected_line + 1);
    status_bar_set_right_text(right_text);
    status_bar_draw();
}

/* ------------------------------------------------------------------
 * Keys and mouse
 * ------------------------------------------------------------------ */

static void handle_key(int key)
{
    if (topmenu_handle_key(key)) return;

    switch (key) {
    case KEY_UP:
        if (selected_line > 0) selected_line--;
        break;
    case KEY_DOWN:
        if (selected_line < example_line_count() - 1) selected_line++;
        break;
    case KEY_HOME:
        selected_line = 0;
        break;
    case KEY_END:
        selected_line = example_line_count() - 1;
        break;
    }
}

static void handle_click(int x, int y)
{
    rectangle_t inside;
    int line;

    if (topmenu_handle_click(x, y)) return;

    rectangle_inside_frame(&main_frame, &inside);
    if (rectangle_contains(&inside, x, y)) {
        line = y - inside.y;
        if (line < example_line_count()) selected_line = line;
    }
}

void panels_handle_event(input_event_t *event)
{
    if (event->type == INPUT_KEY) {
        handle_key(event->key);
    } else if (event->type == INPUT_CLICK) {
        handle_click(event->x, event->y);
    }
}
