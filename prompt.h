#ifndef __PROMPT_H
#define __PROMPT_H

#define U_NAME 256
#define S_NAME 256

extern char now[4096];

void present_directory(char* current_dir);

void prompt(int var,char* home,char* path);


#endif