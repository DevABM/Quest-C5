#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

void find_sh(const char *path) {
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
            find_sh(fullpath);
        } else if (S_ISREG(st.st_mode)) {
            int len = strlen(entry->d_name);
            if (len > 3 && strcmp(entry->d_name + len - 3, ".sh") == 0) {
                char name[4096];
                strncpy(name, entry->d_name, len - 3);
                name[len - 3] = '\0';
                printf("%s\n", name);
            }
        }
    }
    closedir(dir);
}

int main() {
    find_sh(".");
    return 0;
}