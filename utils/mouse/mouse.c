/*
 * MOUSE.C - Text mode mouse through INT 33h.
 * None of the functions used here pass pointers, so DOS/4GW can
 * forward them to the real mode driver without any extra work.
 */
#include <string.h>
#include <i86.h>
#include "mouse/mouse.h"
#include "screen/screen.h"

static int mouse_found = 0;
static int mouse_visible = 0;

static void call_mouse_driver(union REGS *registers)
{
    int386(0x33, registers, registers);
}

int mouse_init(void)
{
    union REGS registers;

    /* Function 0: reset the driver and check that it exists */
    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x0000;
    call_mouse_driver(&registers);
    mouse_found = (registers.w.ax == 0xFFFF);
    mouse_visible = 0;

    if (!mouse_found) {
        return 0;
    }

    /* The driver thinks the screen has 25 rows. Tell it the real size.
       In text mode mouse coordinates are "pixels": cell * 8. */
    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x0007;                         /* horizontal range */
    registers.w.cx = 0;
    registers.w.dx = screen_width * 8 - 1;
    call_mouse_driver(&registers);

    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x0008;                         /* vertical range */
    registers.w.cx = 0;
    registers.w.dx = screen_height * 8 - 1;
    call_mouse_driver(&registers);

    mouse_show();
    return 1;
}

void mouse_show(void)
{
    union REGS registers;

    if (!mouse_found || mouse_visible) return;
    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x0001;
    call_mouse_driver(&registers);
    mouse_visible = 1;
}

void mouse_hide(void)
{
    union REGS registers;

    if (!mouse_found || !mouse_visible) return;
    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x0002;
    call_mouse_driver(&registers);
    mouse_visible = 0;
}

void mouse_read(int *x, int *y, int *buttons)
{
    union REGS registers;

    if (!mouse_found) {
        *x = -1;
        *y = -1;
        *buttons = 0;
        return;
    }
    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x0003;
    call_mouse_driver(&registers);
    *buttons = registers.w.bx;
    *x = registers.w.cx / 8;
    *y = registers.w.dx / 8;
}
