/*
 * FILELIST.C - Writes the list of files to compile, so the MAKEFILE
 * never has to be edited by hand.
 *
 * wmake cannot search for files by itself, so the MAKEFILE builds and
 * runs this small program first. It takes MAIN.C from the main folder
 * and every .C file inside the folders SRC and UTILS (with all their
 * subfolders) and writes OBJ\OBJECTS.MK with:
 *
 *   - OBJECTS: the list of all the .OBJ files of the program
 *   - one rule per file: how to compile it into OBJ\
 *
 * All the .OBJ files go to the same folder, so two .C files with the
 * same name in different folders are not allowed (it says so).
 *
 * It also creates the folders OBJ and BIN if they do not exist.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dos.h>
#include <direct.h>

#define MAX_FILES     500
#define MAX_PATH_SIZE 144

#define OBJECT_FOLDER  "obj"
#define PROGRAM_FOLDER "bin"
#define OUTPUT_FILE    "obj\\objects.mk"

typedef struct {
    char source[MAX_PATH_SIZE];     /* src\editor\editor.c          */
    char name[13];                  /* editor  (without extension)  */
} source_file_t;

static source_file_t files[MAX_FILES];
static int file_count = 0;
static int problems = 0;

static void make_lower_case(char *text)
{
    while (*text != 0) {
        *text = (char)tolower((unsigned char)*text);
        text++;
    }
}

/* Does the file name end with ".C"? */
static int is_c_file(const char *name)
{
    int length = strlen(name);

    return length > 2 && name[length - 2] == '.' &&
           toupper((unsigned char)name[length - 1]) == 'C';
}

static void add_file(const char *folder, const char *file_name)
{
    source_file_t *file;
    int i;

    if (file_count >= MAX_FILES) {
        printf("FILELIST: too many .C files (more than %d).\n", MAX_FILES);
        problems++;
        return;
    }

    file = &files[file_count];
    if (folder == NULL) {
        strcpy(file->source, file_name);            /* main folder */
    } else {
        sprintf(file->source, "%s\\%s", folder, file_name);
    }
    make_lower_case(file->source);

    strncpy(file->name, file_name, 12);
    file->name[12] = 0;
    *strchr(file->name, '.') = 0;           /* remove the extension */
    make_lower_case(file->name);

    for (i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, file->name) == 0) {
            printf("FILELIST: two files with the same name:\n");
            printf("          %s\n          %s\n", files[i].source, file->source);
            printf("          Rename one of them.\n");
            problems++;
            return;
        }
    }
    file_count++;
}

/* The main folder must only have MAIN.C: any other .C file there is
   left out of the program, with a warning (an old file, maybe) */
static void search_main_folder(void)
{
    struct find_t found;
    unsigned result;
    int main_found = 0;

    result = _dos_findfirst("*.c", _A_NORMAL | _A_RDONLY | _A_ARCH, &found);
    while (result == 0) {
        if (stricmp(found.name, "main.c") == 0) {
            add_file(NULL, found.name);
            main_found = 1;
        } else if (is_c_file(found.name)) {
            printf("FILELIST: %s is left out: only MAIN.C belongs in the main folder.\n",
                   found.name);
        }
        result = _dos_findnext(&found);
    }
    _dos_findclose(&found);

    if (!main_found) {
        printf("FILELIST: MAIN.C not found. Run wmake in the project folder.\n");
        problems++;
    }
}

/* Look for .C files in a folder and, one by one, in its subfolders */
static void search_folder(const char *folder)
{
    struct find_t found;
    char pattern[MAX_PATH_SIZE];
    char subfolder[MAX_PATH_SIZE];
    unsigned result;

    sprintf(pattern, "%s\\*.*", folder);
    result = _dos_findfirst(pattern, _A_NORMAL | _A_SUBDIR | _A_RDONLY | _A_ARCH,
                            &found);
    while (result == 0) {
        if (found.attrib & _A_SUBDIR) {
            if (strcmp(found.name, ".") != 0 && strcmp(found.name, "..") != 0) {
                sprintf(subfolder, "%s\\%s", folder, found.name);
                search_folder(subfolder);
            }
        } else if (is_c_file(found.name)) {
            add_file(folder, found.name);
        }
        result = _dos_findnext(&found);
    }
    _dos_findclose(&found);
}

static int write_list(void)
{
    FILE *output;
    int i;

    mkdir(OBJECT_FOLDER);                   /* fails if it exists: fine */
    mkdir(PROGRAM_FOLDER);

    output = fopen(OUTPUT_FILE, "wt");
    if (output == NULL) {
        printf("FILELIST: cannot write %s\n", OUTPUT_FILE);
        return 0;
    }

    fprintf(output, "# OBJECTS.MK - written by TOOLS\\FILELIST.EXE every time wmake runs.\n");
    fprintf(output, "# Do not edit it: just add or remove .C files in SRC or UTILS.\n\n");

    fprintf(output, "OBJECTS =");
    for (i = 0; i < file_count; i++) {
        fprintf(output, " &\n    obj\\%s.obj", files[i].name);
    }
    fprintf(output, "\n\n");

    for (i = 0; i < file_count; i++) {
        fprintf(output, "obj\\%s.obj: %s .AUTODEPEND\n", files[i].name,
                files[i].source);
        fprintf(output, "    $(CC) $(CFLAGS) -fo=$@ %s\n\n", files[i].source);
    }

    if (fclose(output) != 0) {
        printf("FILELIST: cannot write %s\n", OUTPUT_FILE);
        return 0;
    }
    return 1;
}

int main(void)
{
    search_main_folder();
    search_folder("src");
    search_folder("utils");

    if (file_count == 0) {
        printf("FILELIST: no .C files found. Run wmake in the project folder.\n");
        return 1;
    }
    if (problems > 0) return 1;
    if (!write_list()) return 1;

    printf("FILELIST: %d source files.\n", file_count);
    return 0;
}
