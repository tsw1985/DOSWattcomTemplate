/*
 * MOUSE.H - Mouse support through INT 33h
 * (works with CTMOUSE, MOUSE.COM or the Windows 98 DOS box driver)
 */
#ifndef MOUSE_H
#define MOUSE_H

#define MOUSE_LEFT_BUTTON  1
#define MOUSE_RIGHT_BUTTON 2

int  mouse_init(void);      /* returns 1 if a mouse driver is present */
void mouse_show(void);
void mouse_hide(void);

/* Position in text cells, and which buttons are down (MOUSE_..._BUTTON) */
void mouse_read(int *x, int *y, int *buttons);

#endif
