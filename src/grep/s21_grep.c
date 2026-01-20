#include "s21_grep.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s [OPTION]... PATTERN [FILE]...\n", prog_name);
    exit(1);
}

int add_pattern(char ***patterns, int *count, const char *pattern) {
    char **tmp = realloc(*patterns, (*count + 1) * sizeof(char *));
    if (!tmp) return -1;
    *patterns = tmp;
    (*patterns)[*count] = strdup(pattern);
    if (!(*patterns)[*count]) return -1;
    (*count)++;
    return 0;
}

int parse_flags(int argc, char *argv[], Flags *flags, char ***patterns,
                int *pattern_count, char ***files, int *file_count) {
    int opt;
    memset(flags, 0, sizeof(Flags));
    *patterns = NULL;
    *pattern_count = 0;
    *files = NULL;
    *file_count = 0;

    while ((opt = getopt(argc, argv, "e:ivcln")) != -1) {
        switch (opt) {
            case 'e':
                flags->e_flag = true;
                if (add_pattern(patterns, pattern_count, optarg)) return -1;
                break;
            case 'i':
                flags->i_flag = true;
                break;
            case 'v':
                flags->v_flag = true;
                break;
            case 'c':
                flags->c_flag = true;
                break;
            case 'l':
                flags->l_flag = true;
                break;
            case 'n':
                flags->n_flag = true;
                break;
            default:
                print_usage(argv[0]);
        }
    }

    if (!flags->e_flag && optind < argc) {
        if (add_pattern(patterns, pattern_count, argv[optind++])) return -1;
    }

    if (*pattern_count == 0) {
        print_usage(argv[0]);
    }

    while (optind < argc) {
        char **tmp = realloc(*files, (*file_count + 1) * sizeof(char *));
        if (!tmp) return -1;
        *files = tmp;
        (*files)[*file_count] = argv[optind++];
        (*file_count)++;
    }

    return 0;
}

void free_patterns(char **patterns, int count) {
    for (int i = 0; i < count; i++) {
        free(patterns[i]);
    }
    free(patterns);
}

bool match_any_pattern(char *line, char **patterns, int pattern_count,
                       Flags flags) {
    bool matched = false;
    regex_t *regexes = malloc(pattern_count * sizeof(regex_t));
    if (!regexes) return false;

    int reg_flags = REG_EXTENDED | (flags.i_flag ? REG_ICASE : 0);

    for (int i = 0; i < pattern_count; i++) {
        if (regcomp(&regexes[i], patterns[i], reg_flags) != 0) {
            continue;
        }
    }

    for (int i = 0; i < pattern_count; i++) {
        if (regexec(&regexes[i], line, 0, NULL, 0) == 0) {
            matched = true;
            break;
        }
    }

    for (int i = 0; i < pattern_count; i++) {
        regfree(&regexes[i]);
    }
    free(regexes);
    return matched;
}

int process_files(char **files, int file_count, char **patterns,
                  int pattern_count, Flags flags) {
    int total_match_count = 0;
    bool multi_file = (file_count > 1);

    for (int f = 0; f < file_count; f++) {
        FILE *fp = fopen(files[f], "r");
        if (!fp) {
            continue;
        }

        char *line = NULL;
        size_t len = 0;
        ssize_t read;
        int line_num = 0;
        int file_match_count = 0;
        bool file_has_match = false;

        while ((read = getline(&line, &len, fp)) != -1) {
            line_num++;
            bool is_match = match_any_pattern(line, patterns, pattern_count, flags);
            if (flags.v_flag) is_match = !is_match;

            if (is_match) {
                file_match_count++;
                file_has_match = true;

                if (flags.c_flag || flags.l_flag) {
                } else {
                    if (multi_file) {
                        printf("%s:", files[f]);
                    }
                    if (flags.n_flag) {
                        printf("%d:", line_num);
                    }
                    if (read > 0 && line[read - 1] == '\n') {
                        line[read - 1] = '\0';
                    }
                    printf("%s\n", line);
                }
            }
        }

        if (flags.c_flag) {
            if (multi_file) {
                printf("%s:", files[f]);
            }
            printf("%d\n", file_match_count);
        } else if (flags.l_flag && file_has_match) {
            printf("%s\n", files[f]);
        }

        total_match_count += file_match_count;
        free(line);
        fclose(fp);
    }

    return total_match_count;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
    }

    Flags flags;
    char **patterns = NULL;
    int pattern_count = 0;
    char **files = NULL;
    int file_count = 0;

    if (parse_flags(argc, argv, &flags, &patterns, &pattern_count, &files,
                    &file_count) != 0) {
        fprintf(stderr, "Error parsing arguments or allocating memory.\n");
        exit(1);
    }

    if (file_count == 0) {
        free_patterns(patterns, pattern_count);
        exit(0);
    }

    process_files(files, file_count, patterns, pattern_count, flags);

    free_patterns(patterns, pattern_count);
    
    return 0;
}
