#ifndef DATA_FILES_H
#define DATA_FILES_H

#include <stddef.h>

/* Resolve files alongside the project data regardless of whether the app was
   started from the project directory or its parent directory. */
int getDataFilePath(const char *fileName, char *path, size_t pathSize);

#endif
