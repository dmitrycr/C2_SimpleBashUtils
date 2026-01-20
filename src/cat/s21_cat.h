#ifndef S21_CAT_H
#define S21_CAT_h

#include "../common/common.h"

typedef struct {
  int flag_b;
  int flag_e;  // and flag -v
  int flag_n;
  int flag_s;
  int flag_t;  // and -v
               // int flag_E; // only -e
               // int flag_T; // only -t
} options_cat;

static void print_char(char c, options_cat* options);
static int process_file(const char* filename, options_cat* options);
int cat(int argc, char** argv, options_cat* options);

#endif