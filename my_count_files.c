#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>

void count_files_dirs(const char *path, int *file_count, int *dir_count) {
    struct dirent *entry;
    DIR *dp = opendir(path);
    if (!dp) return;

    while ((entry = readdir(dp)) != NULL) {
        // Skip "." and ".."
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        char fullpath[4096];
        snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);

        struct stat st;
        if (stat(fullpath, &st) == -1) continue;

        if (S_ISREG(st.st_mode)) {
            (*file_count)++;
        } else if (S_ISDIR(st.st_mode)) {
            (*dir_count)++;
            count_files_dirs(fullpath, file_count, dir_count);
        }
    }
    closedir(dp);
}

int main() {
    int file_count = 0, dir_count = 1; // Start with 1 to include "."
    count_files_dirs(".", &file_count, &dir_count);
    printf("Regular files: %d\n", file_count);
    printf("Directories: %d\n", dir_count);
    return 0;
}