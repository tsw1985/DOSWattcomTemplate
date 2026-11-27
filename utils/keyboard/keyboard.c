/*
 * KEYBOARD.C - Keyboard input through the BIOS (INT 16h AH=10h).
 *
 * <bios.h> is not used: in Watcom C/C++ 11.0 it declares the same
 * structures as <i86.h> (REGS, ...) and both cannot be included in
 * the same file. Everything here only needs <i86.h>.
 */
#include <string.h>
#include <i86.h>
#include "keyboard/keyboard.h"

/* BIOS data area. With DOS/4GW the first megabyte is mapped 1:1.
   The keyboard buffer is a ring with a head and a tail pointer.
   The flags byte has bit 0 = right Shift, bit 1 = left Shift. */
#define BIOS_KEYBOARD_FLAGS (*(volatile unsigned char  *)0x417)
#define BIOS_KEYBOARD_HEAD  (*(volatile unsigned short *)0x41A)
#define BIOS_KEYBOARD_TAIL  (*(volatile unsigned short *)0x41C)

/* A key is waiting when the head and the tail of the buffer differ.
   This is used instead of INT 16h AH=11h because that function
   answers in the Zero Flag, which int386() does not return. */
int keyboard_key_waiting(void)
{
    if (BIOS_KEYBOARD_HEAD != BIOS_KEYBOARD_TAIL) {
        return 1;
    }
    return 0;
}

int keyboard_shift_pressed(void)
{
    return (BIOS_KEYBOARD_FLAGS & 0x03) != 0;
}

/* Scan codes of the keys that move the cursor (for Shift+key):
   arrows, Home, End, Page Up/Down, Insert, Delete, also with Ctrl */
static int is_movement_scan_code(unsigned scan_code)
{
    switch (scan_code) {
    case 0x47: case 0x48: case 0x49:            /* Home Up PageUp     */
    case 0x4B: case 0x4D:                       /* Left Right         */
    case 0x4F: case 0x50: case 0x51:            /* End Down PageDown  */
    case 0x52: case 0x53:                       /* Insert Delete      */
    case 0x73: case 0x74: case 0x75: case 0x76: /* Ctrl+Left ...      */
    case 0x77: case 0x84: case 0x8D: case 0x91: /* Ctrl+Home ...      */
    case 0x92: case 0x93:                       /* Ctrl+Insert/Delete */
        return 1;
    }
    return 0;
}

int keyboard_read_key(void)
{
    union REGS registers;
    unsigned ascii, scan_code;
    int shift;
    int key;

    /* INT 16h AH=10h: wait for a key of the enhanced keyboard */
    memset(&registers, 0, sizeof(registers));
    registers.h.ah = 0x10;
    int386(0x16, &registers, &registers);

    ascii     = registers.h.al;
    scan_code = registers.h.ah;
    shift     = keyboard_shift_pressed();

    /* Extended keys have ASCII 0. The grey keys (arrows, Home, ...)
       of the enhanced keyboard have ASCII 0xE0. */
    if (ascii == 0 || (ascii == 0xE0 && scan_code != 0)) {
        key = 0x100 + scan_code;
        if (shift && is_movement_scan_code(scan_code)) key |= KEY_WITH_SHIFT;
        return key;
    }

    /* Shift + numeric keypad with NumLock off gives digits ("8" for
       Up...). Like in Windows, treat it as Shift + movement key. */
    if (shift && scan_code <= 0x53 && is_movement_scan_code(scan_code) &&
        ((ascii >= '0' && ascii <= '9') || ascii == '.')) {
        return (0x100 + scan_code) | KEY_WITH_SHIFT;
    }

    /* Ctrl+Shift+letter (Ctrl+Shift+K, Ctrl+Shift+Z...). Backspace,
       Tab, Enter and Escape also have codes below 32: keep them plain. */
    if (shift && ascii < 32 && ascii != KEY_BACKSPACE && ascii != KEY_TAB &&
        ascii != KEY_ENTER && ascii != KEY_ESCAPE) {
        return ascii | KEY_WITH_SHIFT;
    }
    return ascii;
}

int keyboard_alt_letter(int key)
{
    /* Scan codes of the letter keys, in keyboard order */
    static const char first_row[]  = "QWERTYUIOP";   /* 0x10 .. 0x19 */
    static const char second_row[] = "ASDFGHJKL";    /* 0x1E .. 0x26 */
    static const char third_row[]  = "ZXCVBNM";      /* 0x2C .. 0x32 */
    int scan_code;

    if (key < 0x100 || key > 0x1FF) return 0;
    scan_code = key - 0x100;

    if (scan_code >= 0x10 && scan_code <= 0x19) return first_row[scan_code - 0x10];
    if (scan_code >= 0x1E && scan_code <= 0x26) return second_row[scan_code - 0x1E];
    if (scan_code >= 0x2C && scan_code <= 0x32) return third_row[scan_code - 0x2C];
    return 0;
}

/* INT 2Fh AX=1680h "release time slice". In a Windows 98 DOS box this
   stops the program from using 100% CPU while it waits for input.
   On plain MS-DOS it simply does nothing. */
void keyboard_release_cpu(void)
{
    union REGS registers;

    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x1680;
    int386(0x2F, &registers, &registers);
}
