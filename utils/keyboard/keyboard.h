/*
 * KEYBOARD.H - Keyboard through the BIOS (INT 16h)
 */
#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "keyboard/keys.h"

int  keyboard_key_waiting(void);     /* 1 if a key is waiting to be read */
int  keyboard_read_key(void);        /* wait for a key, return its KEY_ code */
int  keyboard_shift_pressed(void);   /* 1 if a Shift key is held down now */

/* For an Alt+letter key, the letter ('A'..'Z'). 0 for any other key. */
int  keyboard_alt_letter(int key);

/* Give the CPU back to Windows 98 while we wait (does nothing in DOS) */
void keyboard_release_cpu(void);

#endif
