#include <stdio.h>
#include <string.h>

#include "data_files.h"

int getDataFilePath(const char *fileName, char *path, size_t pathSize)
{
    FILE *probe;
    int length;

    if (fileName == NULL || path == NULL || pathSize == 0)
        return 0;

    probe = fopen("users.txt", "r");
    if (probe != NULL) {
        fclose(probe);
        length = snprintf(path, pathSize, "%s", fileName);
        return length >= 0 && (size_t)length < pathSize;
    }

    probe = fopen("IT_Helpdesk_Manager/users.txt", "r");
    if (probe != NULL) {
        fclose(probe);
        length = snprintf(path, pathSize, "IT_Helpdesk_Manager/%s", fileName);
        return length >= 0 && (size_t)length < pathSize;
    }

    length = snprintf(path, pathSize, "%s", fileName);
    return length >= 0 && (size_t)length < pathSize;
}
