/*
 * TOPMENU.C - The menu bar and its drop-down menus.
 *
 *  - F10 opens the first menu, Alt+letter opens that menu.
 *  - In an open menu: Up/Down choose, Left/Right change menu,
 *    Enter or the red letter run the command, Escape closes.
 *  - The mouse: click a title to open it, click an item to run it.
 *  - The shortcut keys (Ctrl+S, F9...) of all items work at any time.
 */
#include <string.h>
#include <ctype.h>
#include "common/app.h"
#include "panels/panels.h"
#include "common/colors.h"
#include "screen/screen.h"
#include "keyboard/keyboard.h"
#include "input/input.h"
#include "topmenu/topmenu.h"
#include "topmenu/file/file.h"
#include "topmenu/options/options.h"
#include "topmenu/help/help.h"

/* The menus, in the order they appear on the bar */
static menu_t *menu_list[] = {
    &file_menu,
    &options_menu,
    &help_menu
};

#define MENU_COUNT ((int)(sizeof(menu_list) / sizeof(menu_list[0])))

#define FIRST_TITLE_X 1     /* column of the first title           */
#define TITLE_SPACING 2     /* spaces between titles               */

/* Column where the title of a menu starts (with its padding space) */
static int title_x(int menu_index)
{
    int x = FIRST_TITLE_X;
    int i;

    for (i = 0; i < menu_index; i++) {
        x += strlen(menu_list[i]->title) + TITLE_SPACING;
    }
    return x;
}

/* Which menu title is at column x, or -1 */
static int menu_at_column(int x)
{
    int i, start;

    for (i = 0; i < MENU_COUNT; i++) {
        start = title_x(i);
        if (x >= start && x < start + (int)strlen(menu_list[i]->title) + 2) {
            return i;
        }
    }
    return -1;
}

/* Draw a text with its hotkey letter in another color */
static void draw_label(int x, int y, char *label, char hotkey,
                       unsigned char color, unsigned char hotkey_color)
{
    int i;
    int hotkey_done = 0;

    for (i = 0; label[i] != 0; i++) {
        if (!hotkey_done && toupper(label[i]) == toupper(hotkey)) {
            screen_put_char(x + i, y, (unsigned char)label[i], hotkey_color);
            hotkey_done = 1;
        } else {
            screen_put_char(x + i, y, (unsigned char)label[i], color);
        }
    }
}

/* The bar. open_menu = index of the open menu, or -1 */
static void draw_bar(int open_menu)
{
    int i, x;
    unsigned char color, hotkey_color;
    int name_length = strlen(APP_NAME " " APP_VERSION);

    screen_fill(0, 0, screen_width, 1, ' ', COLOR_MENU_BAR);
    for (i = 0; i < MENU_COUNT; i++) {
        x = title_x(i);
        color = COLOR_MENU_BAR;
        hotkey_color = COLOR_MENU_HOTKEY;
        if (i == open_menu) {
            color = COLOR_MENU_SELECTED;
            hotkey_color = COLOR_MENU_SELECTED_HOTKEY;
        }
        screen_put_char(x, 0, ' ', color);
        draw_label(x + 1, 0, menu_list[i]->title, menu_list[i]->title[0],
                   color, hotkey_color);
        screen_put_char(x + 1 + strlen(menu_list[i]->title), 0, ' ', color);
    }

    /* Name and version on the right, if there is room */
    if (title_x(MENU_COUNT) + name_length < screen_width) {
        screen_put_text(screen_width - name_length - 1, 0,
                        APP_NAME " " APP_VERSION, COLOR_MENU_BAR);
    }
}

void topmenu_draw(void)
{
    draw_bar(-1);
}

/* Size and place of the drop-down box of a menu */
static void dropdown_box(int menu_index, rectangle_t *box,
                         int *label_width)
{
    menu_t *menu = menu_list[menu_index];
    int widest_label = 0, widest_shortcut = 0;
    int i, length;

    for (i = 0; i < menu->item_count; i++) {
        if (menu->items[i].label == NULL) continue;
        length = strlen(menu->items[i].label);
        if (length > widest_label) widest_label = length;
        length = strlen(menu->items[i].shortcut_text);
        if (length > widest_shortcut) widest_shortcut = length;
    }

    *label_width = widest_label;
    box->width = 2 + widest_label + 3 + widest_shortcut + 2;
    box->height = menu->item_count + 2;
    box->x = title_x(menu_index);
    box->y = 1;
    if (box->x + box->width > screen_width) {
        box->x = screen_width - box->width;
    }
}

static void draw_dropdown(int menu_index, int selected_item)
{
    menu_t *menu = menu_list[menu_index];
    menu_item_t *item;
    rectangle_t box;
    int label_width, i, y;
    unsigned char color, hotkey_color;

    dropdown_box(menu_index, &box, &label_width);
    screen_fill(box.x, box.y, box.width, box.height, ' ', COLOR_MENU_BAR);
    screen_draw_frame(&box, 0, COLOR_MENU_BAR, NULL, COLOR_MENU_BAR);

    for (i = 0; i < menu->item_count; i++) {
        item = &menu->items[i];
        y = box.y + 1 + i;

        if (item->label == NULL) {
            /* Separator: a line that touches both sides of the frame */
            screen_fill(box.x + 1, y, box.width - 2, 1, 0xC4, COLOR_MENU_BAR);
            screen_put_char(box.x, y, 0xC3, COLOR_MENU_BAR);
            screen_put_char(box.x + box.width - 1, y, 0xB4, COLOR_MENU_BAR);
            continue;
        }

        color = COLOR_MENU_BAR;
        hotkey_color = COLOR_MENU_HOTKEY;
        if (i == selected_item) {
            color = COLOR_MENU_SELECTED;
            hotkey_color = COLOR_MENU_SELECTED_HOTKEY;
        }
        screen_fill(box.x + 1, y, box.width - 2, 1, ' ', color);
        draw_label(box.x + 2, y, item->label, item->hotkey, color,
                   hotkey_color);
        screen_put_text(box.x + 2 + label_width + 3, y, item->shortcut_text,
                        color);
    }
}

/* The next item that is not a separator, going in 'direction' */
static int next_item(int menu_index, int item, int direction)
{
    menu_t *menu = menu_list[menu_index];
    int tries;

    for (tries = 0; tries < menu->item_count; tries++) {
        item = (item + direction + menu->item_count) % menu->item_count;
        if (menu->items[item].label != NULL) return item;
    }
    return 0;
}

static int first_item(int menu_index)
{
    return next_item(menu_index, -1, 1);
}

/* The item whose hotkey is this letter, or -1 */
static int item_with_hotkey(int menu_index, int key)
{
    menu_t *menu = menu_list[menu_index];
    int i;

    if (key < 32 || key > 255) return -1;
    for (i = 0; i < menu->item_count; i++) {
        if (menu->items[i].label != NULL &&
            toupper(menu->items[i].hotkey) == toupper(key)) {
            return i;
        }
    }
    return -1;
}

/* The menu whose title starts with this letter, or -1 */
static int menu_with_letter(int letter)
{
    int i;

    for (i = 0; i < MENU_COUNT; i++) {
        if (toupper(menu_list[i]->title[0]) == toupper(letter)) return i;
    }
    return -1;
}

/* Show an open menu until the user chooses an item or closes it.
   Returns the action to run, or NULL. */
static menu_action_t run_open_menu(int menu_index)
{
    input_event_t event;
    rectangle_t box;
    int label_width;
    int selected = first_item(menu_index);
    int index, other_menu;
    menu_t *menu;

    while (1) {
        menu = menu_list[menu_index];
        panels_draw_everything();
        draw_bar(menu_index);
        draw_dropdown(menu_index, selected);
        screen_set_cursor(-1, -1);
        screen_update();

        input_wait(&event);

        if (event.type == INPUT_KEY) {
            switch (event.key) {
            case KEY_ESCAPE:
            case KEY_F10:
                return NULL;
            case KEY_LEFT:
                menu_index = (menu_index + MENU_COUNT - 1) % MENU_COUNT;
                selected = first_item(menu_index);
                break;
            case KEY_RIGHT:
                menu_index = (menu_index + 1) % MENU_COUNT;
                selected = first_item(menu_index);
                break;
            case KEY_UP:
                selected = next_item(menu_index, selected, -1);
                break;
            case KEY_DOWN:
                selected = next_item(menu_index, selected, 1);
                break;
            case KEY_HOME:
                selected = first_item(menu_index);
                break;
            case KEY_END:
                selected = next_item(menu_index, 0, -1);
                break;
            case KEY_ENTER:
                return menu->items[selected].action;
            default:
                /* Alt+letter of another menu: open that one */
                other_menu = menu_with_letter(keyboard_alt_letter(event.key));
                if (keyboard_alt_letter(event.key) != 0 && other_menu >= 0) {
                    menu_index = other_menu;
                    selected = first_item(menu_index);
                    break;
                }
                /* The red letter of an item */
                index = item_with_hotkey(menu_index, event.key);
                if (index >= 0) return menu->items[index].action;
                break;
            }
        } else if (event.type == INPUT_CLICK) {
            if (event.y == 0) {
                /* On the bar: another title opens it, the same closes */
                other_menu = menu_at_column(event.x);
                if (other_menu < 0 || other_menu == menu_index) return NULL;
                menu_index = other_menu;
                selected = first_item(menu_index);
                continue;
            }
            dropdown_box(menu_index, &box, &label_width);
            if (!rectangle_contains(&box, event.x, event.y)) return NULL;
            index = event.y - box.y - 1;
            if (index >= 0 && index < menu->item_count &&
                menu->items[index].label != NULL) {
                return menu->items[index].action;
            }
        }
    }
}

/* Open a menu and run the chosen command (after closing the menu) */
static void open_menu(int menu_index)
{
    menu_action_t action = run_open_menu(menu_index);

    if (action != NULL) {
        action();
    }
}

int topmenu_handle_key(int key)
{
    int i, j, menu_index;

    /* Shortcut keys of all the items */
    for (i = 0; i < MENU_COUNT; i++) {
        for (j = 0; j < menu_list[i]->item_count; j++) {
            if (menu_list[i]->items[j].shortcut_key == key &&
                menu_list[i]->items[j].label != NULL && key != 0) {
                menu_list[i]->items[j].action();
                return 1;
            }
        }
    }

    if (key == KEY_F10) {
        open_menu(0);
        return 1;
    }

    /* Alt + first letter of a title */
    if (keyboard_alt_letter(key) != 0) {
        menu_index = menu_with_letter(keyboard_alt_letter(key));
        if (menu_index >= 0) {
            open_menu(menu_index);
            return 1;
        }
    }
    return 0;
}

int topmenu_handle_click(int x, int y)
{
    int menu_index;

    if (y != 0) return 0;
    menu_index = menu_at_column(x);
    if (menu_index >= 0) {
        open_menu(menu_index);
    }
    return 1;
}
