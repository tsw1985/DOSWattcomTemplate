/*
 * HELP.C - The Help menu.
 */
#include <stdlib.h>
#include "common/app.h"
#include "panels/panels.h"
#include "keyboard/keys.h"
#include "dialogs/dialogs.h"
#include "topmenu/help/help.h"

static void keyboard_help_command(void)
{
    static char *lines[] = {
        "F10, Alt+letter  Open a menu",
        "F1               This help",
        "F4               Settings",
        "Alt+X            Exit",
        "",
        "Up, Down         Choose a line",
        NULL
    };

    panels_draw_everything();
    dialog_show_text(" Keyboard Shortcuts ", lines, NULL);
}

static void about_command(void)
{
    static char *lines[] = {
        APP_NAME " " APP_VERSION,
        "",
        "A text mode program for MS-DOS.",
        "Made with Watcom C/C++ and DOS/4GW.",
        NULL
    };

    panels_draw_everything();
    dialog_show_text(" About ", lines, NULL);
}

static menu_item_t help_items[] = {
    { "Keyboard Shortcuts", 'K', "F1", KEY_F1, keyboard_help_command },
    MENU_SEPARATOR,
    { "About " APP_NAME,    'A', "",   0,      about_command         }
};

menu_t help_menu = { "Help", help_items, MENU_ITEM_COUNT(help_items) };
