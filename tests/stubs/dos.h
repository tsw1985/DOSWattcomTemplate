/* DOS.H - (Linux tests only) fake Watcom header: files and drives */
#ifndef DOS_STUB_H
#define DOS_STUB_H

#define _A_NORMAL 0x00
#define _A_RDONLY 0x01
#define _A_SUBDIR 0x10
#define _A_ARCH   0x20

struct find_t {
    char     name[13];
    unsigned attrib;
    void    *search;        /* used by the fake version only */
    int      position;
};

unsigned _dos_findfirst(const char *pattern, unsigned attributes,
                        struct find_t *found);
unsigned _dos_findnext(struct find_t *found);
unsigned _dos_findclose(struct find_t *found);
void     _dos_getdrive(unsigned *drive);
void     _dos_setdrive(unsigned drive, unsigned *drive_count);

#endif
