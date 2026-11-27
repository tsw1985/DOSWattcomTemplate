/*
 * INPUT.H - Wait for the next key press or mouse action
 */
#ifndef INPUT_H
#define INPUT_H

/* Types of event */
#define INPUT_KEY    1      /* a key was pressed                        */
#define INPUT_CLICK  2      /* the left mouse button went down          */
#define INPUT_DRAG   3      /* the mouse moved with the left button down */

typedef struct {
    int type;               /* INPUT_KEY, INPUT_CLICK or INPUT_DRAG     */
    int key;                /* for INPUT_KEY: the KEY_ code             */
    int x;                  /* for the mouse: position in text cells    */
    int y;
    int double_click;       /* for INPUT_CLICK: 1 if it was a double click */
} input_event_t;

void input_wait(input_event_t *event);

#endif
