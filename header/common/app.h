/*
 * APP.H - Things every part of the program uses: the name, the
 * version, the path sizes, and the functions MAIN.C offers to the rest.
 */
#ifndef APP_H
#define APP_H

/* First the compiler's own path sizes (see below) */
#include <stdlib.h>

/* The name shown on the screen, and the name of the program files
   (8 letters at most: MYAPP.EXE, MYAPP.CFG) */
#define APP_NAME      "MYAPP"
#define APP_FILE_NAME "MYAPP"
#define APP_VERSION   "0.1"

/* ------------------------------------------------------------------
 * Path buffer sizes. Watcom 11 defines _MAX_DRIVE, _MAX_DIR, _MAX_FNAME
 * and _MAX_EXT in <stdlib.h> (3, 130, 9, 5) but not _MAX_PATH. Only
 * the missing ones are defined here, after <stdlib.h>: defining one
 * before it, with another value, is an error ("not identical").
 * ------------------------------------------------------------------ */
#ifndef _MAX_PATH
#define _MAX_PATH  260
#endif
#ifndef _MAX_DRIVE
#define _MAX_DRIVE 3
#endif
#ifndef _MAX_DIR
#define _MAX_DIR   256
#endif
#ifndef _MAX_FNAME
#define _MAX_FNAME 256
#endif
#ifndef _MAX_EXT
#define _MAX_EXT   256
#endif

/* ------------------------------------------------------------------
 * Functions of MAIN.C
 * ------------------------------------------------------------------ */

void app_quit(void);                     /* end the program (no questions) */

/* Switch to 25 or 50 rows now. Stops the program if out of memory. */
void app_change_screen_rows(int rows);

#endif
