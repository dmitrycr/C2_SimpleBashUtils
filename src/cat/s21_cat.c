#include "s21_cat.h" 

int main(int argc, char **argv) {
    options_cat options = {0};
    return cat(argc, argv, &options);
}

static void print_char(char c, options_cat *options) {
    int show_specSimvol = options->flag_e || options->flag_t;
    if (show_specSimvol) {
        if (c == '\t') {
            printf("^I");
        } else {
            putchar(c);
        }
        if (c == '\n') {
            printf("$");
        } else {
            putchar(c);
        }
    }
}

static int process_file(const char *filename, options_cat *options) {
    FILE *file;

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("ERROR: ");
        return 1;
    }

    int c;

    while ((fgetc(file)) != EOF) {
        
    }
    
}

int cat(int argc, char **argv, options_cat *options) {
    int opt;
    int options_index = 0;

    static struct option long_options[] = {
        {"flag_b", no_argument, 0, 'b'},
        {"flag_e", no_argument, 0, 'e'},
        {"flag_n", no_argument, 0, 'n'},
        {"flag_s", no_argument, 0, 's'},
        {"flag_t", no_argument, 0, 't'},
        {0, 0, 0, 0}
    };

    while ((opt = getopt_long(argc, argv, "benst", long_options, &options_index)) != -1) {
        switch (opt) {
            case 'b':
                options -> flag_b = 1;
                break;
            case 'e': 
                options -> flag_e = 1;
                break;
            case 'n':
                options -> flag_n = 1;
                break;
            case 's': 
                options -> flag_s = 1;
                break;
            case 't':
                options -> flag_t = 1;
                break;
            default:
                return 1;
        }
    }

    if (optind >= argc) {
        process_file(NULL, options);
        return 0;
    }

    int ret = 0;
    for (int i = optind; i < argc; i++) {
        ret = 1;
    }

    return ret;
}
