/*
 * COLORS.H - All the colors of the program, in one place.
 *
 * A color is: background * 16 + foreground. Only backgrounds 0-7 are
 * used, so nothing blinks in a Windows 98 window.
 *
 *   0 black   1 blue    2 green   3 cyan    4 red    5 magenta
 *   6 brown   7 grey    8-15: the same, bright (8 = dark grey,
 *   9 light blue, A light green, B light cyan, C light red,
 *   D light magenta, E yellow, F white)
 *
 * Add here the colors of new sections (never write a color number
 * directly in the code).
 */
#ifndef COLORS_H
#define COLORS_H

/* Top menu */
#define COLOR_MENU_BAR              0x70   /* black on grey             */
#define COLOR_MENU_HOTKEY           0x74   /* the red letter (Alt+key)  */
#define COLOR_MENU_SELECTED         0x0F   /* open title / chosen item  */
#define COLOR_MENU_SELECTED_HOTKEY  0x0C

/* Status bar */
#define COLOR_STATUS_BAR            0x1F

/* Panels */
#define COLOR_FRAME                 0x08   /* panel without focus       */
#define COLOR_FRAME_FOCUSED         0x0B
#define COLOR_TITLE                 0x07
#define COLOR_TITLE_FOCUSED         0x0F
#define COLOR_TEXT                  0x07
#define COLOR_TEXT_BRIGHT           0x0F
#define COLOR_SELECTED              0x1F   /* chosen line, focused panel */
#define COLOR_SELECTED_UNFOCUSED    0x70

/* Dialog boxes */
#define COLOR_DIALOG                0x70
#define COLOR_DIALOG_FRAME          0x7F
#define COLOR_DIALOG_FIELD          0x1F   /* text box                  */
#define COLOR_DIALOG_FIELD_SELECTED 0x30   /* text box, all selected    */

#endif
