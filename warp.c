#include "headers.h"
#include "warp.h"

//  char prev_path[4096];
//  char prev1[4096];


void warp(char *commands[], char *home, char *curr_path) {
    int index = 1;
    // if(commands[index]==NULL){
    //     strcpy(curr_path, home);
    // }
    while (commands[index] != NULL) {
        char *arg = commands[index];

        if (strcmp(arg, "~") == 0 ) {
            strcpy(curr_path, home);
        } else if (strcmp(arg, "-") == 0) {
            char temp[4096];
            strcpy(temp, curr_path);
            strcpy(curr_path, prev_path);
            strcpy(prev_path, temp);
        } else if (strcmp(arg, "..") == 0) {
            char *last_slash = strrchr(curr_path, '/');
            if (last_slash != NULL) {
                *last_slash = '\0';
            }
            if (curr_path[0] == '\0') {
                strcpy(curr_path, "/");
            }
        } else {
            char temp_path[4096];
            if (arg[0] == '~') {
                // Replace tilde with home directory
                strcpy(temp_path, home);
                strcat(temp_path, arg + 1);
            } else if (arg[0] == '/') {
                // Handle absolute path
                strcpy(temp_path, arg);
            } else {
                // Combine with current path
                strcpy(temp_path, curr_path);
                strcat(temp_path, "/");
                strcat(temp_path, arg);
            }
            
            // Check if the directory exists
            if (access(temp_path, F_OK) == 0) {
                strcpy(curr_path, temp_path);
            } else {
                printf("Directory '%s' does not exist.\n", temp_path);
            }
        }

        // Print the current working directory
        printf("%s\n", curr_path);

        index++;
    }
    strcpy(prev1,prev_path);
   strcpy(prev_path, curr_path);
}
