/*
 * PANELS.H - The panels of the window: where they are, drawing all
 * of them, and giving each key or mouse action to the right one.
 *
 * The template has one example panel (a list you can move in). Each
 * real panel of a project goes in its own folder (SRC\NAME\NAME.C),
 * like the explorer or the editor of DOSCODE, and this file only
 * places it on the screen and sends it the keys and clicks.
 */
#ifndef PANELS_H
#define PANELS_H

#include "input/input.h"

/* Draw the menu bar, the panels and the status bar into the screen
   buffer (not yet on the screen: screen_update() does that).
   Dialogs call it first, so they appear on top of the current view. */
void panels_draw_everything(void);

/* Give a key, click or drag to the menu or to the right panel */
void panels_handle_event(input_event_t *event);

#endif
