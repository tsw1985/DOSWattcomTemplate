/*
 * INPUT.C - Wait for a key or a mouse action, giving the CPU back to
 * Windows while nothing happens.
 */
#include <time.h>
#include "input/input.h"
#include "keyboard/keyboard.h"
#include "mouse/mouse.h"

void input_wait(input_event_t *event)
{
    static int old_buttons = 0;
    static clock_t last_click_time = 0;
    static int last_click_x = -1, last_click_y = -1;
    static int drag_x = -1, drag_y = -1;
    int buttons;
    int left_down, left_was_down;
    clock_t now;

    event->key = 0;
    event->double_click = 0;

    while (1) {
        if (keyboard_key_waiting()) {
            event->type = INPUT_KEY;
            event->key = keyboard_read_key();
            return;
        }

        mouse_read(&event->x, &event->y, &buttons);
        left_down     = (buttons & MOUSE_LEFT_BUTTON) != 0;
        left_was_down = (old_buttons & MOUSE_LEFT_BUTTON) != 0;
        old_buttons = buttons;

        /* A click is the moment the left button goes down */
        if (left_down && !left_was_down) {
            now = clock();
            if (event->x == last_click_x && event->y == last_click_y &&
                now - last_click_time < CLOCKS_PER_SEC / 2) {
                event->double_click = 1;
            }
            last_click_time = now;
            last_click_x = event->x;
            last_click_y = event->y;
            drag_x = event->x;
            drag_y = event->y;
            event->type = INPUT_CLICK;
            return;
        }

        /* The button is still down and the mouse moved to another cell */
        if (left_down && (event->x != drag_x || event->y != drag_y)) {
            drag_x = event->x;
            drag_y = event->y;
            event->type = INPUT_DRAG;
            return;
        }

        keyboard_release_cpu();
    }
}
