#include "headers.h"
#include "seek.h"

// ... (other function definitions)
bool is_directory(const char *path) {
    struct stat path_stat;
    if (stat(path, &path_stat) != 0) {
        return false;
    }
    return S_ISDIR(path_stat.st_mode);
}




void seek_recursive(const char *search_term, const char *curr_path, const char *relative_path, bool d_flag, bool f_flag) {
    DIR *dir = opendir(curr_path);
    if (dir == NULL) {
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char entry_path[PATH_MAX1];
        snprintf(entry_path, sizeof(entry_path), "%s/%s", curr_path, entry->d_name);

        if (strcmp(entry->d_name, search_term) == 0) {
            if ((!d_flag && !f_flag) || (d_flag && is_directory(entry_path)) || (f_flag && !is_directory(entry_path))) {
                if (strcmp(relative_path, "") == 0) {
                    printf(".%s\n", entry_path + strlen(curr_path));
                } else {
                    printf(".%s/%s\n", relative_path, entry->d_name);
                }
            }
        }
      //  printf(".%s/%s\n", relative_path, entry->d_name);

        if (is_directory(entry_path)) {
            char sub_relative_path[PATH_MAX1];
            snprintf(sub_relative_path, sizeof(sub_relative_path), "%s/%s", relative_path, entry->d_name);
            seek_recursive(search_term, entry_path, sub_relative_path, d_flag, f_flag);
        }
    }

    closedir(dir);
}


void seek(char *primitives[], char *curr_path, char *home_dir) {
    int flags = 0;
    bool e_flag = false;
    bool d_flag = false;
    bool f_flag = false;
    char search_term[1000];
    char target_dir[1000];

    for (int i = 1; primitives[i] != NULL; i++) {
        if (strcmp(primitives[i], "-e") == 0) {
            e_flag = true;
        } else if (strcmp(primitives[i], "-d") == 0) {
            d_flag = true;
        } else if (strcmp(primitives[i], "-f") == 0) {
            f_flag = true;
        } else {
            strcpy(search_term, primitives[i]);
            if (primitives[i + 1] != NULL) {
                strcpy(target_dir, primitives[i + 1]);
            }
            break;
        }
    }

    if (d_flag && f_flag) {
        printf("Invalid flags!\n");
        return;
    }

    if (!search_term[0]) {
        printf("Search term is missing!\n");
        return;
    }

    if (target_dir[0]) {
        if (target_dir[0] == '~') {
            strcpy(target_dir, home_dir);
            strcat(target_dir, target_dir + 1);
            char target1[4096];
            snprintf(target1, sizeof(target1), "%s%s", home_dir, target_dir);
        }
        if (target_dir[0] == '.') {
            strcpy(target_dir, curr_path);
            strcat(target_dir, target_dir + 1);
            char target2[4096];
            snprintf(target2, sizeof(target2), "%s%s", home_dir, target_dir);
        }
    } else {
        strcpy(target_dir, curr_path);
    }

    seek_recursive(search_term, target_dir, "", d_flag, f_flag);
}
