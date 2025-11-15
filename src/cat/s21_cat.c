#include "s21_cat.h" 

void print_char(char c, options_cat *options) {
    
}

int cat(int argc, char *argv, options_cat *options) {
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

    return 0;
}


int main(int argc, char *argv) {
    options_cat options = {0};
    return cat(argc, argv, &options);
}