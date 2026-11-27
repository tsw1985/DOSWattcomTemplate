/*
 * OPTIONS.C - The Options menu. The settings themselves are in
 * SETTINGS\SETTINGS.C.
 */
#include <stdio.h>
#include <stdlib.h>
#include "common/app.h"
#include "panels/panels.h"
#include "keyboard/keys.h"
#include "status/status.h"
#include "settings/settings.h"
#include "topmenu/options/options.h"

/* Save the settings file and say if it worked */
static void save_settings(void)
{
    if (settings_save()) {
        status_bar_set_message("Settings saved.");
    } else {
        status_bar_set_message("Could not save the settings.");
    }
}

/* The Settings dialog. Changes are applied at once and saved. */
static void settings_command(void)
{
    int old_rows = settings.screen_rows;

    panels_draw_everything();
    if (!settings_dialog()) return;

    if (settings.screen_rows != old_rows) {
        app_change_screen_rows(settings.screen_rows);
    }
    save_settings();
}

/* Quick switch between 80x25 and 80x50 */
static void screen_size_command(void)
{
    if (settings.screen_rows == 50) settings.screen_rows = 25;
    else                            settings.screen_rows = 50;
    app_change_screen_rows(settings.screen_rows);
    save_settings();
}

static menu_item_t options_items[] = {
    { "Settings...",               'S', "F4", KEY_F4, settings_command    },
    { "Screen Size 80x25 / 80x50", 'Z', "",   0,      screen_size_command }
};

menu_t options_menu = { "Options", options_items,
                        MENU_ITEM_COUNT(options_items) };
