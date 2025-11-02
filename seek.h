#ifndef __SEEK_H
#define __SEEK_H

#define PATH_MAX1 1024

bool is_directory(const char *path);

void seek_recursive(const char *search_term, const char *curr_path, const char *relative_path, bool d_flag, bool f_flag);

void seek(char *primitives[], char *curr_path, char *home_dir);

#endif