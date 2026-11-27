/*
 * SCREEN.H - Text screen with a virtual buffer of cells.
 *
 * All drawing goes to a buffer in memory (character + color).
 * screen_update() copies to video memory only the rows that changed.
 * screen_update() is the ONLY function that touches video memory, so
 * a future VESA text mode (132x60, ...) only needs changes in
 * screen_init() and screen_update().
 */
#ifndef SCREEN_H
#define SCREEN_H

/* A rectangle on the screen, in character cells */
typedef struct {
    int x;
    int y;
    int width;
    int height;
} rectangle_t;

extern int screen_width;      /* in columns */
extern int screen_height;     /* in rows    */

int  screen_init(int rows);            /* rows = 25 or 50. 0 = no memory   */
int  screen_init_again(void);          /* set the same mode again          */
void screen_restore_text_mode(void);   /* back to 80x25, clear the screen  */
void screen_redraw_everything(void);   /* the next update rewrites it all  */

void screen_clear(unsigned char color);
void screen_put_char(int x, int y, int character, unsigned char color);
void screen_put_text(int x, int y, const char *text, unsigned char color);

/* Write exactly 'width' cells: the text is cut or padded with spaces */
void screen_put_text_padded(int x, int y, const char *text, int width,
                            unsigned char color);

void screen_fill(int x, int y, int width, int height, int character,
                 unsigned char color);
void screen_draw_frame(rectangle_t *frame, int double_line,
                       unsigned char color, const char *title,
                       unsigned char title_color);

void screen_set_cursor(int x, int y);  /* x < 0 hides the cursor */
void screen_update(void);              /* show the buffer on the screen */

int  rectangle_contains(rectangle_t *rectangle, int x, int y);

/* The area inside a frame (one cell smaller on every side) */
void rectangle_inside_frame(rectangle_t *frame, rectangle_t *inside);

#endif
