/*
 * WATCOM.C - (Linux tests only) Fake versions of the Watcom/DOS
 * functions, good enough to run the program's code in tests.
 * DOS paths use '\': they are changed to '/' here.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glob.h>
#include <sys/stat.h>
#include "i86.h"
#include "dos.h"

int int386(int interrupt_number, union REGS *in, union REGS *out)
{
    (void)interrupt_number;
    *out = *in;
    return 0;
}

static void to_linux_path(const char *dos_path, char *linux_path)
{
    strcpy(linux_path, dos_path);
    for (; *linux_path != 0; linux_path++) {
        if (*linux_path == '\\') *linux_path = '/';
    }
}

char *_fullpath(char *buffer, const char *path, unsigned long size)
{
    strncpy(buffer, path, size - 1);
    buffer[size - 1] = 0;
    return buffer;
}

void _splitpath(const char *path, char *drive, char *folder,
                char *name, char *extension)
{
    const char *slash = strrchr(path, '\\');
    const char *dot;
    const char *file = slash != NULL ? slash + 1 : path;

    drive[0] = 0;
    folder[0] = 0;
    if (slash != NULL) {
        memcpy(folder, path, file - path);
        folder[file - path] = 0;
    }
    dot = strrchr(file, '.');
    if (dot == NULL) dot = file + strlen(file);
    memcpy(name, file, dot - file);
    name[dot - file] = 0;
    strcpy(extension, dot);
}

void _makepath(char *path, const char *drive, const char *folder,
               const char *name, const char *extension)
{
    sprintf(path, "%s%s%s%s%s", drive, folder, name,
            (extension[0] != 0 && extension[0] != '.') ? "." : "", extension);
}

static unsigned fill_found(struct find_t *found)
{
    glob_t *search = (glob_t *)found->search;
    const char *full, *base;
    struct stat information;

    if (found->position >= (int)search->gl_pathc) return 1;
    full = search->gl_pathv[found->position++];
    base = strrchr(full, '/');
    base = base != NULL ? base + 1 : full;
    strncpy(found->name, base, 12);
    found->name[12] = 0;
    found->attrib = 0;
    if (stat(full, &information) == 0 && S_ISDIR(information.st_mode)) {
        found->attrib = _A_SUBDIR;
    }
    return 0;
}

unsigned _dos_findfirst(const char *pattern, unsigned attributes,
                        struct find_t *found)
{
    char linux_pattern[512];
    glob_t *search = (glob_t *)calloc(1, sizeof(glob_t));
    int length;

    (void)attributes;
    to_linux_path(pattern, linux_pattern);
    length = strlen(linux_pattern);
    if (length >= 3 && strcmp(linux_pattern + length - 3, "*.*") == 0) {
        linux_pattern[length - 2] = 0;          /* DOS "*.*" = everything */
    }
    glob(linux_pattern, 0, NULL, search);
    found->search = search;
    found->position = 0;
    return fill_found(found);
}

unsigned _dos_findnext(struct find_t *found)
{
    return fill_found(found);
}

unsigned _dos_findclose(struct find_t *found)
{
    globfree((glob_t *)found->search);
    free(found->search);
    found->search = NULL;
    return 0;
}

void _dos_getdrive(unsigned *drive)
{
    *drive = 3;
}

void _dos_setdrive(unsigned drive, unsigned *drive_count)
{
    (void)drive;
    *drive_count = 26;
}
