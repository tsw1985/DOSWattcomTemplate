/*
 * KEYS.H - Key codes returned by keyboard_read_key()
 *
 *   - normal keys:    their ASCII code (1..255)
 *   - extended keys:  0x100 + the BIOS scan code (F1, arrows, Alt+X...)
 *   - KEY_WITH_SHIFT is added when Shift is held down together with a
 *     movement key (arrows, Home, End, Page Up/Down, Insert, Delete,
 *     also with Ctrl) or with a Ctrl+letter key.
 *     Example: Shift+Left = KEY_LEFT | KEY_WITH_SHIFT
 */
#ifndef KEYS_H
#define KEYS_H

#define KEY_WITH_SHIFT       0x1000

/* Ctrl+letter keys give the codes 1..26 */
#define KEY_CTRL_A           1
#define KEY_CTRL_C           3
#define KEY_CTRL_F           6
#define KEY_CTRL_G           7
#define KEY_BACKSPACE        8
#define KEY_TAB              9
#define KEY_CTRL_K           11
#define KEY_ENTER            13
#define KEY_CTRL_N           14
#define KEY_CTRL_O           15
#define KEY_CTRL_S           19
#define KEY_CTRL_V           22
#define KEY_CTRL_X           24
#define KEY_CTRL_Y           25
#define KEY_CTRL_Z           26
#define KEY_ESCAPE           27
#define KEY_CTRL_BACKSPACE   127

/* Extended keys */
#define KEY_SHIFT_TAB        0x10F
#define KEY_ALT_X            0x12D
#define KEY_F1               0x13B
#define KEY_F2               0x13C
#define KEY_F3               0x13D
#define KEY_F4               0x13E
#define KEY_F5               0x13F
#define KEY_F6               0x140
#define KEY_F7               0x141
#define KEY_F8               0x142
#define KEY_F9               0x143
#define KEY_F10              0x144
#define KEY_HOME             0x147
#define KEY_UP               0x148
#define KEY_PAGE_UP          0x149
#define KEY_LEFT             0x14B
#define KEY_RIGHT            0x14D
#define KEY_END              0x14F
#define KEY_DOWN             0x150
#define KEY_PAGE_DOWN        0x151
#define KEY_INSERT           0x152
#define KEY_DELETE           0x153
#define KEY_SHIFT_F3         0x156
#define KEY_SHIFT_F6         0x159
#define KEY_CTRL_F9          0x166
#define KEY_CTRL_LEFT        0x173
#define KEY_CTRL_RIGHT       0x174
#define KEY_CTRL_END         0x175
#define KEY_CTRL_PAGE_DOWN   0x176
#define KEY_CTRL_HOME        0x177
#define KEY_ALT_1            0x178
#define KEY_ALT_2            0x179
#define KEY_ALT_3            0x17A
#define KEY_CTRL_PAGE_UP     0x184
#define KEY_CTRL_UP          0x18D
#define KEY_CTRL_DOWN        0x191
#define KEY_CTRL_INSERT      0x192
#define KEY_CTRL_DELETE      0x193
#define KEY_CTRL_TAB         0x194

#endif
