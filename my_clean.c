#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

int match(const char *name) {
    int len = strlen(name);
    if (len > 0 && name[len-1] == '~') return 1;
    if (len > 1 && name[0] == '#' && name[len-1] == '#') return 1;
    return 0;
}

void clean(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) return;
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (!strcmp(entry->d_name, ".") || !strcmp(entry->d_name, "..")) continue;
        char fullpath[4096];
        snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);
        struct stat st;
        if (stat(fullpath, &st) == -1) continue;
        if (S_ISDIR(st.st_mode)) {
            clean(fullpath);
        } else if (S_ISREG(st.st_mode) && match(entry->d_name)) {
            printf("%s\n", fullpath);
            remove(fullpath);
        }
    }
    closedir(dir);
}

int main() {
    clean(".");
    return 0;
}