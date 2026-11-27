/*
 * DIALOGS.C - Simple dialog boxes: yes/no question, text input, text.
 */
#include <stdio.h>
#include <string.h>
#include "common/colors.h"
#include "screen/screen.h"
#include "keyboard/keyboard.h"
#include "dialogs/dialogs.h"

/* Draw an empty box in the middle of the screen */
static void draw_box(rectangle_t *box, int width, int height, char *title)
{
    box->width  = width;
    box->height = height;
    box->x = (screen_width - width) / 2;
    box->y = (screen_height - height) / 2;
    screen_fill(box->x, box->y, box->width, box->height, ' ', COLOR_DIALOG);
    screen_draw_frame(box, 1, COLOR_DIALOG_FRAME, title, COLOR_DIALOG_FRAME);
}

int dialog_ask_yes_no(char *question)
{
    rectangle_t box;
    int key;
    int width = strlen(question) + 6;

    if (width < 40) width = 40;
    draw_box(&box, width, 6, " Question ");
    screen_put_text(box.x + 3, box.y + 2, question, COLOR_DIALOG);
    screen_put_text(box.x + 3, box.y + 3,
                    "Y = Yes   N = No   Esc = Cancel", COLOR_DIALOG);
    screen_set_cursor(-1, -1);
    screen_update();

    while (1) {
        key = keyboard_read_key();
        if (key == 'y' || key == 'Y') return DIALOG_YES;
        if (key == 'n' || key == 'N') return DIALOG_NO;
        if (key == KEY_ESCAPE)        return DIALOG_CANCEL;
    }
}

int dialog_input(char *title, char *buffer, int max_length, int select_all)
{
    rectangle_t box;
    int key;
    int length = strlen(buffer);
    int field_width = 60;
    int field_x, field_y;
    int all_selected = select_all && length > 0;
    char *visible_part;

    draw_box(&box, field_width + 6, 6, title);
    field_x = box.x + 3;
    field_y = box.y + 2;
    screen_put_text(field_x, box.y + 3, "Enter = OK   Esc = Cancel",
                    COLOR_DIALOG);

    while (1) {
        /* If the text is longer than the field, show its end */
        visible_part = buffer;
        if (length >= field_width) {
            visible_part = buffer + (length - field_width + 1);
        }
        screen_put_text_padded(field_x, field_y, "", field_width,
                               COLOR_DIALOG_FIELD);
        screen_put_text_padded(field_x, field_y, visible_part,
                               strlen(visible_part),
                               all_selected ? COLOR_DIALOG_FIELD_SELECTED
                                            : COLOR_DIALOG_FIELD);
        screen_set_cursor(field_x + (buffer + length - visible_part), field_y);
        screen_update();

        key = keyboard_read_key();
        if (key == KEY_ENTER)  return 1;
        if (key == KEY_ESCAPE) return 0;

        /* Typing or deleting while all is selected replaces the text */
        if (all_selected && (key == KEY_BACKSPACE || key == KEY_DELETE ||
                             (key >= 32 && key < 256))) {
            length = 0;
            buffer[0] = 0;
            if (key == KEY_BACKSPACE || key == KEY_DELETE) key = 0;
        }
        all_selected = 0;

        if (key == KEY_BACKSPACE) {
            if (length > 0) {
                length--;
                buffer[length] = 0;
            }
        } else if (key >= 32 && key < 256 && length < max_length) {
            buffer[length] = (char)key;
            length++;
            buffer[length] = 0;
        }
    }
}

void dialog_show_text(char *title, char **left_lines, char **right_lines)
{
    rectangle_t box;
    int line_count = 0;
    int right_count = 0;
    int left_width = 0;
    int right_width = 0;
    int width, i, length;

    while (left_lines[line_count] != NULL) {
        length = strlen(left_lines[line_count]);
        if (length > left_width) left_width = length;
        line_count++;
    }
    if (right_lines != NULL) {
        while (right_lines[right_count] != NULL) {
            length = strlen(right_lines[right_count]);
            if (length > right_width) right_width = length;
            right_count++;
        }
    }
    if (right_count > line_count) line_count = right_count;

    width = left_width + 6;
    if (right_count > 0) width += right_width + 4;
    if (width < 30) width = 30;
    if (width > screen_width) width = screen_width;

    draw_box(&box, width, line_count + 5, title);
    for (i = 0; left_lines[i] != NULL; i++) {
        screen_put_text(box.x + 3, box.y + 2 + i, left_lines[i], COLOR_DIALOG);
    }
    for (i = 0; i < right_count; i++) {
        screen_put_text(box.x + 3 + left_width + 4, box.y + 2 + i,
                        right_lines[i], COLOR_DIALOG);
    }
    screen_put_text(box.x + 3, box.y + box.height - 2, "Press any key...",
                    COLOR_DIALOG);
    screen_set_cursor(-1, -1);
    screen_update();
    keyboard_read_key();
}
