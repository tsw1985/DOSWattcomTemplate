/*
 * SETTINGS.H - The user settings, kept in a .CFG file next to the
 * program (MYAPP.CFG next to MYAPP.EXE), and the Settings dialog.
 */
#ifndef SETTINGS_H
#define SETTINGS_H

/* All the settings. To add one: add a field here, give it a default
   value in SETTINGS.C and add a line to the setting_list[] table there. */
typedef struct {
    int screen_rows;        /* 25 or 50 */
} settings_t;

extern settings_t settings;

void  settings_load(char *program_path);   /* argv[0]: finds the .CFG */
int   settings_save(void);                 /* returns 1 if ok          */
char *settings_file_path(void);            /* full name of the .CFG    */

/* The dialog. Returns 1 if the user pressed Enter, 0 for Escape
   (the settings are then as they were before). */
int   settings_dialog(void);

#endif
