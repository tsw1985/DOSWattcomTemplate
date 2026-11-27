/* DIRECT.H - (Linux tests only) fake Watcom header: folders */
#ifndef DIRECT_STUB_H
#define DIRECT_STUB_H

#include <unistd.h>
#include <sys/stat.h>

/* Watcom's mkdir() has one argument */
#define mkdir(path) mkdir((path), 0777)

#endif
