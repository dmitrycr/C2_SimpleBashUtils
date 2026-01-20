#ifndef S21_GREP_H
#define S21_GREP_H

#include <regex.h>
#include <stdbool.h>

typedef struct {
    bool e_flag;
    bool i_flag;
    bool v_flag;
    bool c_flag;
    bool l_flag;
    bool n_flag;
} Flags;

int parse_flags(int argc, char *argv[], Flags *flags, char ***patterns,
                int *pattern_count, char ***files, int *file_count);
int add_pattern(char ***patterns, int *count, const char *pattern);
void free_patterns(char **patterns, int count);
int process_files(char **files, int file_count, char **patterns,
                  int pattern_count, Flags flags);

#endif
