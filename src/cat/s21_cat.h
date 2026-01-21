#ifndef S21_CAT_H
#define S21_CAT_H

// #include "../common/common.h"  // ← временно уберите, если не используется

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int flag_b;
  int flag_e;
  int flag_n;
  int flag_s;
  int flag_t;
} options_cat;

int cat(int argc, char** argv, options_cat* options);

#endif
