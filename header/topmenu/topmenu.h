/*
 * TOPMENU.H - The menu bar on the first row (File, Options, Help...)
 * and its drop-down menus.
 *
 * Each menu lives in its own folder (TOPMENU\FILE, TOPMENU\HELP...)
 * and is just a table of menu_item_t. To add a command to a menu,
 * add a line to that table. To add a whole menu, add it to the
 * menu list in TOPMENU.C.
 */
#ifndef TOPMENU_H
#define TOPMENU_H

#include <stddef.h>         /* NULL, used by MENU_SEPARATOR */

typedef void (*menu_action_t)(void);

typedef struct {
    char *label;            /* text of the item; NULL = separator line   */
    char  hotkey;           /* letter that chooses it in the open menu   */
    char *shortcut_text;    /* shown on the right, for example "Ctrl+S"  */
    int   shortcut_key;     /* key that runs it from anywhere, 0 = none  */
    menu_action_t action;   /* function to call                          */
} menu_item_t;

typedef struct {
    char        *title;     /* the first letter + Alt opens the menu */
    menu_item_t *items;
    int          item_count;
} menu_t;

/* A separator line inside a menu table */
#define MENU_SEPARATOR { NULL, 0, NULL, 0, NULL }

/* Number of entries of a menu table */
#define MENU_ITEM_COUNT(table) ((int)(sizeof(table) / sizeof(table[0])))

void topmenu_draw(void);

/* F10 or Alt+letter open a menu; shortcut keys run their command.
   Returns 1 if the key was used. */
int  topmenu_handle_key(int key);

/* A click on the first row. Returns 1 if it was used. */
int  topmenu_handle_click(int x, int y);

#endif
