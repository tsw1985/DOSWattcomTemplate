/*
 * SCREEN.C - Text mode screen (80x25 or 80x50) at segment B800h.
 */
#include <stdlib.h>
#include <string.h>
#include <i86.h>
#include "screen/screen.h"
#include "mouse/mouse.h"

int screen_width = 80;
int screen_height = 25;

/* With DOS/4GW (flat memory model) the first megabyte of memory is
   mapped 1:1, so color text video memory is at linear address 0xB8000. */
#define VIDEO_MEMORY ((unsigned short *)0xB8000)

static unsigned short *wanted_cells = NULL;  /* what we want on screen  */
static unsigned short *shown_cells  = NULL;  /* what is in video memory */
static int wanted_rows = 50;
static int cursor_x = -1;
static int cursor_y = -1;

/* Call the video BIOS (INT 10h) */
static void call_video_bios(union REGS *registers)
{
    int386(0x10, registers, registers);
}

/* Move or hide the blinking hardware cursor */
static void set_hardware_cursor(int x, int y)
{
    union REGS registers;

    if (x < 0) {
        /* Hide: a cursor shape with start line 0x20 means "invisible" */
        memset(&registers, 0, sizeof(registers));
        registers.h.ah = 0x01;
        registers.w.cx = 0x2000;
        call_video_bios(&registers);
        return;
    }

    /* Cursor shape: the two bottom lines of the character cell */
    memset(&registers, 0, sizeof(registers));
    registers.h.ah = 0x01;
    if (screen_height > 25) {
        registers.h.ch = 6;      /* 8x8 font  */
        registers.h.cl = 7;
    } else {
        registers.h.ch = 13;     /* 8x16 font */
        registers.h.cl = 14;
    }
    call_video_bios(&registers);

    /* Cursor position */
    memset(&registers, 0, sizeof(registers));
    registers.h.ah = 0x02;
    registers.h.bh = 0;
    registers.h.dh = (unsigned char)y;
    registers.h.dl = (unsigned char)x;
    call_video_bios(&registers);
}

int screen_init(int rows)
{
    union REGS registers;
    int size;

    wanted_rows = rows;

    /* Mode 3: 80x25 color text */
    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x0003;
    call_video_bios(&registers);

    /* Load the 8x8 font: on VGA this gives 50 rows */
    if (rows > 25) {
        memset(&registers, 0, sizeof(registers));
        registers.w.ax = 0x1112;
        registers.h.bl = 0;
        call_video_bios(&registers);
    }

    /* Turn off blinking, so bright backgrounds are allowed */
    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x1003;
    registers.h.bl = 0;
    call_video_bios(&registers);

    /* Read the real screen size from the BIOS data area */
    screen_width  = *(unsigned short *)0x44A;
    screen_height = *(unsigned char *)0x484 + 1;
    if (screen_width < 80)  screen_width = 80;
    if (screen_height < 25) screen_height = 25;

    /* (Re)allocate the two buffers */
    free(wanted_cells);
    free(shown_cells);
    size = screen_width * screen_height * 2;
    wanted_cells = (unsigned short *)malloc(size);
    shown_cells  = (unsigned short *)malloc(size);
    if (wanted_cells == NULL || shown_cells == NULL) {
        return 0;
    }

    screen_clear(0x07);
    screen_redraw_everything();

    cursor_x = -2;          /* force the next screen_set_cursor() call */
    screen_set_cursor(-1, -1);
    return 1;
}

int screen_init_again(void)
{
    return screen_init(wanted_rows);
}

void screen_restore_text_mode(void)
{
    union REGS registers;

    memset(&registers, 0, sizeof(registers));
    registers.w.ax = 0x0003;        /* 80x25, also clears the screen */
    call_video_bios(&registers);
    set_hardware_cursor(0, 0);
}

void screen_redraw_everything(void)
{
    /* Fill the "shown" buffer with garbage so every row looks changed */
    if (shown_cells != NULL) {
        memset(shown_cells, 0xFF, screen_width * screen_height * 2);
    }
}

void screen_clear(unsigned char color)
{
    screen_fill(0, 0, screen_width, screen_height, ' ', color);
}

void screen_put_char(int x, int y, int character, unsigned char color)
{
    if (x < 0 || y < 0 || x >= screen_width || y >= screen_height) {
        return;             /* outside the screen: ignore */
    }
    wanted_cells[y * screen_width + x] =
        (unsigned short)((color << 8) | (character & 0xFF));
}

void screen_put_text(int x, int y, const char *text, unsigned char color)
{
    while (*text != 0) {
        screen_put_char(x, y, (unsigned char)*text, color);
        x++;
        text++;
    }
}

void screen_put_text_padded(int x, int y, const char *text, int width,
                            unsigned char color)
{
    int i;
    int character;

    for (i = 0; i < width; i++) {
        character = ' ';
        if (text != NULL && *text != 0) {
            character = (unsigned char)*text;
            text++;
        }
        screen_put_char(x + i, y, character, color);
    }
}

void screen_fill(int x, int y, int width, int height, int character,
                 unsigned char color)
{
    int column, row;

    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            screen_put_char(x + column, y + row, character, color);
        }
    }
}

/* Draw a frame with code page 437 box characters */
void screen_draw_frame(rectangle_t *frame, int double_line,
                       unsigned char color, const char *title,
                       unsigned char title_color)
{
    int top_left, top_right, bottom_left, bottom_right;
    int horizontal, vertical;
    int i;
    int right  = frame->x + frame->width - 1;
    int bottom = frame->y + frame->height - 1;

    if (double_line) {
        top_left = 0xC9;    top_right = 0xBB;
        bottom_left = 0xC8; bottom_right = 0xBC;
        horizontal = 0xCD;  vertical = 0xBA;
    } else {
        top_left = 0xDA;    top_right = 0xBF;
        bottom_left = 0xC0; bottom_right = 0xD9;
        horizontal = 0xC4;  vertical = 0xB3;
    }

    screen_put_char(frame->x, frame->y, top_left,     color);
    screen_put_char(right,    frame->y, top_right,    color);
    screen_put_char(frame->x, bottom,   bottom_left,  color);
    screen_put_char(right,    bottom,   bottom_right, color);

    for (i = frame->x + 1; i < right; i++) {
        screen_put_char(i, frame->y, horizontal, color);
        screen_put_char(i, bottom,   horizontal, color);
    }
    for (i = frame->y + 1; i < bottom; i++) {
        screen_put_char(frame->x, i, vertical, color);
        screen_put_char(right,    i, vertical, color);
    }

    if (title != NULL && title[0] != 0) {
        int max_length = frame->width - 4;
        int length = strlen(title);
        if (length > max_length) length = max_length;
        if (length > 0) {
            screen_put_text_padded(frame->x + 2, frame->y, title, length,
                                   title_color);
        }
    }
}

void screen_set_cursor(int x, int y)
{
    if (x == cursor_x && y == cursor_y) {
        return;             /* nothing changed: avoid a BIOS call */
    }
    cursor_x = x;
    cursor_y = y;
    set_hardware_cursor(x, y);
}

void screen_update(void)
{
    int y;
    int row_bytes = screen_width * 2;
    int mouse_hidden = 0;
    unsigned short *wanted_row;
    unsigned short *shown_row;

    for (y = 0; y < screen_height; y++) {
        wanted_row = wanted_cells + y * screen_width;
        shown_row  = shown_cells  + y * screen_width;

        if (memcmp(wanted_row, shown_row, row_bytes) != 0) {
            /* The mouse driver draws its cursor in video memory, so
               hide it while we write, or it leaves garbage behind. */
            if (!mouse_hidden) {
                mouse_hide();
                mouse_hidden = 1;
            }
            memcpy(VIDEO_MEMORY + y * screen_width, wanted_row, row_bytes);
            memcpy(shown_row, wanted_row, row_bytes);
        }
    }

    if (mouse_hidden) {
        mouse_show();
    }
}

int rectangle_contains(rectangle_t *rectangle, int x, int y)
{
    if (x < rectangle->x || y < rectangle->y)       return 0;
    if (x >= rectangle->x + rectangle->width)       return 0;
    if (y >= rectangle->y + rectangle->height)      return 0;
    return 1;
}

void rectangle_inside_frame(rectangle_t *frame, rectangle_t *inside)
{
    inside->x = frame->x + 1;
    inside->y = frame->y + 1;
    inside->width  = frame->width - 2;
    inside->height = frame->height - 2;
}
