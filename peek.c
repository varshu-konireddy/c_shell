#include "headers.h"
#include "peek.h"

void print_color(const char *str, const char *color_code) {
    printf("%s%s\033[0m", color_code, str);
}

int compare_names(const void *a, const void *b) {
    return strcasecmp(*(const char **)a, *(const char **)b);
}


void print_file_info(const char *path, const char *name) {
    struct stat file_stat;
    if (lstat(path, &file_stat) == 0) {
        printf((S_ISDIR(file_stat.st_mode)) ? "d" : ((file_stat.st_mode & S_IXUSR) ? "e" : "-"));
        printf((file_stat.st_mode & S_IRUSR) ? "r" : "-");
        printf((file_stat.st_mode & S_IWUSR) ? "w" : "-");
        printf((file_stat.st_mode & S_IXGRP) ? "r" : "-");
        printf((file_stat.st_mode & S_IWGRP) ? "w" : "-");
        printf((file_stat.st_mode & S_IXOTH) ? "r" : "-");
        printf((file_stat.st_mode & S_IWOTH) ? "w" : "-");
            printf(" %2lu", (unsigned long)file_stat.st_nlink);
            printf(" %s", getpwuid(file_stat.st_uid)->pw_name);
            printf(" %s", getpwuid(file_stat.st_gid)->pw_name);
            printf(" %8lld ", (long long)file_stat.st_size);

        char modified_time[50];
        strftime(modified_time, sizeof(modified_time), "%b %d %H:%M", localtime(&file_stat.st_mtime));
        printf("%s ", modified_time);
    }
}

void list_files(const char *dir_path, int all_flag, int info_flag) {
    DIR *dir;
    struct dirent *entry;

    if ((dir = opendir(dir_path)) == NULL) {
      //  printf("3\n");
        perror("peek");
        return;
    }

    char **names = NULL;
    int name_count = 0;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.' && !all_flag) {
            continue; 
        }

        names = realloc(names, (name_count + 1) * sizeof(char *));
        names[name_count] = strdup(entry->d_name);
        name_count++;
    }

    qsort(names, name_count, sizeof(char *), compare_names);

    // Print the sorted names
    for (int i = 0; i < name_count; i++) {
        struct stat file_stat;
        char full_path[4096];
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, names[i]);

        if (lstat(full_path, &file_stat) == 0) {
            if (info_flag) {
                print_file_info(full_path, names[i]);
            }
            if (S_ISDIR(file_stat.st_mode)) {
                print_color(names[i], "\033[34m"); 
            } else if (file_stat.st_mode & S_IXUSR) {
                print_color(names[i], "\033[32m"); 
            } else {
                print_color(names[i], "\033[0m");  
            }

            printf("\n");
        }
        free(names[i]);
    }
    free(names);

    closedir(dir);
}

void peek(char *primitives[], char *curr_path, char *home_dir, char *prev1) {
    int all_flag = 0;
    int info_flag = 0;
    char *path = curr_path;

    for (int i = 1; primitives[i] != NULL; i++) {
        if (strcmp(primitives[i], "-a") == 0) {
            all_flag = 1;
        } else if (strcmp(primitives[i], "-l") == 0) {
            info_flag = 1;
        } else if (strcmp(primitives[i], "-la") == 0 || strcmp(primitives[i], "-al") == 0) {
            all_flag = 1;
            info_flag = 1;
        }}

    for (int i = 1; primitives[i] != NULL; i++) {
        if (strcmp(primitives[i], "-a") == 0) {
            all_flag = 1;
        } else if (strcmp(primitives[i], "-l") == 0) {
            info_flag = 1;
        } else if (strcmp(primitives[i], "-la") == 0 || strcmp(primitives[i], "-al") == 0) {
            all_flag = 1;
            info_flag = 1;
        } 
        else if(strcmp(primitives[i],"~")==0){
            path=home_dir;
        }
        else if(strcmp(primitives[i],"-")==0){
            list_files(prev1,all_flag,info_flag);
            return;
        }
        else if (strcmp(primitives[i], "..") == 0) {
            char temp_path[4096];
            strcpy(temp_path, path);
            char *last_slash = strrchr(temp_path, '/');
            if (last_slash != NULL) {
                *last_slash = '\0';
            }
             list_files(temp_path, all_flag, info_flag);
             return;
            }
        else if(strcmp(primitives[i],".")==0){
            path=curr_path;
        }
      
        else if (primitives[i][0] == '~' && (primitives[i][1] == '\0' || primitives[i][1] == '/')) {
                // Handle ~/...
                char expanded_path[4096];
                char expanded_path2[4096];
                snprintf(expanded_path, sizeof(expanded_path), "%s/%s", home_dir, primitives[i] + 1);
                if(opendir(expanded_path)==NULL){
                    snprintf(expanded_path2, sizeof(expanded_path2), "/%s", primitives[i] + 1);
                    path = expanded_path2;
                list_files(expanded_path2, all_flag, info_flag);
                return;
                }
                path = expanded_path;
                list_files(expanded_path, all_flag, info_flag);
                return;}
           else{
            if(strncmp(primitives[i],home_dir,sizeof(home_dir))==0){
              //  printf("1\n");
                path=primitives[i];
                printf("%s\n",path);
                list_files(path, all_flag, info_flag);
                return;
            }
            else{
            char expanded_path1[4096];
            snprintf(expanded_path1, sizeof(expanded_path1), "%s/%s", curr_path, primitives[i] );
            path = expanded_path1;
            list_files(expanded_path1, all_flag, info_flag);
            return;}
        }
        }

    DIR *dir;
    struct dirent *entry;
    if ((dir = opendir(path)) == NULL) {
        perror("peek");
        return;
    }

    
    char **names = NULL;
    int name_count = 0;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.' && !all_flag) {
            continue; 
        }

        names = realloc(names, (name_count + 1) * sizeof(char *));
        names[name_count] = strdup(entry->d_name);
        name_count++;
    }

    
    qsort(names, name_count, sizeof(char *), compare_names);

  
    for (int i = 0; i < name_count; i++) {
        struct stat file_stat;
        char full_path[4096];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, names[i]);

        if (lstat(full_path, &file_stat) == 0) {
            if (info_flag) {
                print_file_info(full_path, names[i]);
            }
            if (S_ISDIR(file_stat.st_mode)) {
                print_color(names[i], "\033[34m"); 
            } else if (file_stat.st_mode & S_IXUSR) {
                print_color(names[i], "\033[32m"); 
            } else {
                print_color(names[i], "\033[0m");  
            }

            printf("\n");
        }
        free(names[i]);
    }
    free(names);

    closedir(dir);
}
