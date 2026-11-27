/*
 * FILE.C - The File menu. Add New, Open, Save... here when the
 * program works with files (see DOSCODE for a full example).
 */
#include "common/app.h"
#include "keyboard/keys.h"
#include "topmenu/file/file.h"

void file_exit(void)
{
    app_quit();
}

static menu_item_t file_items[] = {
    { "Exit", 'X', "Alt+X", KEY_ALT_X, file_exit }
};

menu_t file_menu = { "File", file_items, MENU_ITEM_COUNT(file_items) };
