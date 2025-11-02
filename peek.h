#ifndef __PEEK_H
#define __PEEK_H

void print_color(const char *str, const char *color_code);

int compare_names(const void *a, const void *b);

void print_file_info(const char *path, const char *name);

void list_files(const char *dir_path, int all_flag, int info_flag);

void peek(char *primitives[], char *curr_path, char *home_dir, char *prev1);

#endif
