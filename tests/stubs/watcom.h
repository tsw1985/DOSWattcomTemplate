/*
 * WATCOM.H - (Linux tests only) Declarations of the Watcom/DOS only
 * functions, so gcc can compile the program's code. Given to gcc with
 * -include. The fake versions are in WATCOM.C.
 */
#ifndef WATCOM_STUB_H
#define WATCOM_STUB_H

/* No #include here on purpose: this file must not hide a missing
   #include in the program's code (Watcom would fail on it). */
int   strcasecmp(const char *a, const char *b);
int   strncasecmp(const char *a, const char *b, unsigned long length);
#define stricmp  strcasecmp
#define strnicmp strncasecmp

char *_fullpath(char *buffer, const char *path, unsigned long size);
void  _splitpath(const char *path, char *drive, char *folder,
                 char *name, char *extension);
void  _makepath(char *path, const char *drive, const char *folder,
                const char *name, const char *extension);

#endif
