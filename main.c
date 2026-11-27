/*
 * MAIN.C - MYAPP: a text mode program for MS-DOS.
 *
 * This file only starts the program and runs the main loop:
 *   1. wait for a key or a mouse action
 *   2. give it to the panels (PANELS.C sends it to the right place)
 *   3. draw everything again
 *
 * Usage:  MYAPP [/25 | /50]
 *         /25, /50 = use 80x25 or 80x50 this time, whatever the
 *                    settings say
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include "common/app.h"
#include "screen/screen.h"
#include "mouse/mouse.h"
#include "input/input.h"
#include "panels/panels.h"
#include "status/status.h"
#include "settings/settings.h"

static int running = 1;

/* ------------------------------------------------------------------
 * Functions offered to the rest of the program (see COMMON\APP.H)
 * ------------------------------------------------------------------ */

void app_quit(void)
{
    running = 0;
}

void app_change_screen_rows(int rows)
{
    if (!screen_init(rows)) {
        mouse_hide();
        screen_restore_text_mode();
        printf("Not enough memory to change the screen size.\n");
        exit(1);
    }
    mouse_init();           /* the mouse must learn the new size */
}

/* ------------------------------------------------------------------
 * Start
 * ------------------------------------------------------------------ */

int main(int argument_count, char *arguments[])
{
    int rows;
    int i;
    input_event_t event;

    /* Ctrl+C and Ctrl+Break must not stop the program */
    signal(SIGINT, SIG_IGN);
#ifdef SIGBREAK
    signal(SIGBREAK, SIG_IGN);
#endif

    /* Settings from MYAPP.CFG (next to the EXE), or the defaults */
    settings_load(arguments[0]);
    rows = settings.screen_rows;

    for (i = 1; i < argument_count; i++) {
        if (strcmp(arguments[i], "/25") == 0) rows = 25;
        if (strcmp(arguments[i], "/50") == 0) rows = 50;
    }

    if (!screen_init(rows)) {
        printf("Not enough memory.\n");
        return 1;
    }
    mouse_init();
    status_bar_set_message("Ready. F10 opens the menu, F1 shows the keys.");

    while (running) {
        panels_draw_everything();
        screen_update();

        input_wait(&event);
        status_bar_set_message("");
        panels_handle_event(&event);
    }

    mouse_hide();
    screen_restore_text_mode();
    printf(APP_NAME " finished.\n");
    return 0;
}
