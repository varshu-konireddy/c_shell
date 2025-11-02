#ifndef HEADERS_H_
#define HEADERS_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <pwd.h>
#include <dirent.h>
#include <time.h>
#include <stdbool.h>
#include <sys/wait.h>
#include <limits.h>

#define MAX_PAST_COMMANDS 15

typedef struct {
    char command[4096];
    //char arguments[4096];
} PastCommand;


extern char prev_path[4096];
extern char home_dir[4096];
extern char curr_path[4096];


#define MAX_PATH_LENGTH 1024




#include "prompt.h"
#endif