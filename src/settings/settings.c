/*
 * SETTINGS.C - User settings and the Settings dialog.
 *
 * The settings are saved in MYAPP.CFG (APP_FILE_NAME), in the same
 * folder as the program, as plain text that can also be edited by hand:
 *
 *     ; comment
 *     rows=50
 *
 * Unknown names and invalid values are ignored (the default stays).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common/app.h"
#include "common/colors.h"
#include "screen/screen.h"
#include "keyboard/keyboard.h"
#include "text/text.h"
#include "settings/settings.h"

#define MAX_CHOICES 4

/* Default values, used when there is no settings file */
settings_t settings = {
    50                      /* screen_rows */
};

/* One line of the dialog: the values a setting can take, and the
   names shown for them */
typedef struct {
    char *label;                    /* text in the dialog      */
    char *name_in_file;             /* name in the .CFG file   */
    int  *value;                    /* field of 'settings'     */
    int   choice_count;
    int   choices[MAX_CHOICES];
    char *choice_names[MAX_CHOICES];
} setting_t;

static setting_t setting_list[] = {
    { "Screen size", "rows", &settings.screen_rows, 2,
      { 25, 50 }, { "80x25", "80x50" } }
};

#define SETTING_COUNT ((int)(sizeof(setting_list) / sizeof(setting_list[0])))

static char file_path[_MAX_PATH] = APP_FILE_NAME ".CFG";

/* Position of the current value in the list of choices */
static int current_choice(setting_t *setting)
{
    int i;

    for (i = 0; i < setting->choice_count; i++) {
        if (setting->choices[i] == *setting->value) return i;
    }
    return 0;
}

/* Set a setting from a "name=value" line of the file */
static void set_from_file(char *name, char *text)
{
    int i, j;
    int number = atoi(text);

    for (i = 0; i < SETTING_COUNT; i++) {
        if (stricmp(name, setting_list[i].name_in_file) != 0) continue;
        for (j = 0; j < setting_list[i].choice_count; j++) {
            if (setting_list[i].choices[j] == number) {
                *setting_list[i].value = number;
            }
        }
    }
}

void settings_load(char *program_path)
{
    char drive[_MAX_DRIVE], folder[_MAX_DIR], name[_MAX_FNAME], extension[_MAX_EXT];
    FILE *file;
    char line[128];
    char *text, *equal_sign;

    /* argv[0] is the full path of the program (DOS 3 or later) */
    if (program_path != NULL && program_path[0] != 0) {
        _splitpath(program_path, drive, folder, name, extension);
        _makepath(file_path, drive, folder, APP_FILE_NAME, "CFG");
    }

    file = fopen(file_path, "rt");
    if (file == NULL) return;           /* no file yet: keep the defaults */

    while (fgets(line, sizeof(line), file) != NULL) {
        text = text_trim(line);
        if (text[0] == 0 || text[0] == ';' || text[0] == '#') continue;
        equal_sign = strchr(text, '=');
        if (equal_sign == NULL) continue;
        *equal_sign = 0;
        set_from_file(text_trim(text), text_trim(equal_sign + 1));
    }
    fclose(file);
}

char *settings_file_path(void)
{
    return file_path;
}

int settings_save(void)
{
    FILE *file;
    int i, j;

    file = fopen(file_path, "wt");
    if (file == NULL) return 0;

    fprintf(file, "; " APP_NAME " settings (Options > Settings in " APP_NAME ")\n");
    for (i = 0; i < SETTING_COUNT; i++) {
        /* A comment with the valid values, then the value */
        fprintf(file, ";\n; %s:", setting_list[i].label);
        for (j = 0; j < setting_list[i].choice_count; j++) {
            fprintf(file, " %d=%s", setting_list[i].choices[j],
                    setting_list[i].choice_names[j]);
        }
        fprintf(file, "\n%s=%d\n", setting_list[i].name_in_file,
                *setting_list[i].value);
    }
    if (fclose(file) != 0) return 0;
    return 1;
}

/* ------------------------------------------------------------------
 * The dialog
 * ------------------------------------------------------------------ */

/* Move a setting to the next (step 1) or previous (step -1) choice */
static void change_setting(setting_t *setting, int step)
{
    int index = (current_choice(setting) + step + setting->choice_count) %
                setting->choice_count;
    *setting->value = setting->choices[index];
}

int settings_dialog(void)
{
    int old_values[SETTING_COUNT];
    rectangle_t box;
    char text[40];
    int selected = 0;
    int i, key;
    unsigned char color;

    /* Remember the values, to undo the changes if Escape is pressed */
    for (i = 0; i < SETTING_COUNT; i++) {
        old_values[i] = *setting_list[i].value;
    }

    box.width = 50;
    box.height = SETTING_COUNT + 7;
    box.x = (screen_width - box.width) / 2;
    box.y = (screen_height - box.height) / 2;

    while (1) {
        screen_fill(box.x, box.y, box.width, box.height, ' ', COLOR_DIALOG);
        screen_draw_frame(&box, 1, COLOR_DIALOG_FRAME, " Settings ",
                          COLOR_DIALOG_FRAME);

        for (i = 0; i < SETTING_COUNT; i++) {
            color = COLOR_DIALOG;
            if (i == selected) color = COLOR_DIALOG_FIELD;
            sprintf(text, "< %s >",
                    setting_list[i].choice_names[current_choice(&setting_list[i])]);
            screen_put_text_padded(box.x + 3, box.y + 2 + i,
                                   setting_list[i].label, 20, COLOR_DIALOG);
            screen_put_text_padded(box.x + 24, box.y + 2 + i, text, 12, color);
        }

        screen_put_text(box.x + 3, box.y + box.height - 3,
                        "Up/Down choose   Left/Right/Space change",
                        COLOR_DIALOG);
        screen_put_text(box.x + 3, box.y + box.height - 2,
                        "Enter = Save     Esc = Cancel", COLOR_DIALOG);
        screen_set_cursor(-1, -1);
        screen_update();

        key = keyboard_read_key();
        switch (key) {
        case KEY_UP:
            if (selected > 0) selected--;
            break;
        case KEY_DOWN:
            if (selected < SETTING_COUNT - 1) selected++;
            break;
        case KEY_LEFT:
            change_setting(&setting_list[selected], -1);
            break;
        case KEY_RIGHT:
        case ' ':
            change_setting(&setting_list[selected], 1);
            break;
        case KEY_ENTER:
            return 1;
        case KEY_ESCAPE:
            for (i = 0; i < SETTING_COUNT; i++) {
                *setting_list[i].value = old_values[i];
            }
            return 0;
        }
    }
}
