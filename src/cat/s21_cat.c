#include "s21_cat.h"

static void print_char(char c, options_cat* options, int* line_num,
                       int* blank_line_pending) {
  // Обработка -s: сжатие пустых строк
  if (options->flag_s && c == '\n') {
    if (*blank_line_pending) {
      return;  // пропускаем лишнюю пустую строку
    }
    *blank_line_pending = 1;
  } else {
    *blank_line_pending = 0;
  }

  // Нумерация строк
  if ((options->flag_n || options->flag_b) && c != '\n') {
    if (*line_num == 0) {
      if (!options->flag_b || c != '\n') {
        printf("%6d\t", 1);
        *line_num = 1;
      }
    }
  }

  // Отображение специальных символов
  if (options->flag_t && c == '\t') {
    printf("^I");
  } else if (options->flag_e && c == '\n') {
    putchar('$');
    putchar('\n');
  } else {
    putchar(c);
  }

  // Увеличение номера строки после \n
  if (c == '\n') {
    if (options->flag_n) {
      (*line_num)++;
      if (options->flag_b && *line_num > 1) {
        // Для -b номера только для непустых строк — будем корректировать в
        // основном цикле
      }
    }
  }
}

static int process_file(const char* filename, options_cat* options) {
  FILE* file = stdin;
  if (filename != NULL) {
    file = fopen(filename, "r");
    if (!file) {
      perror(filename);
      return 1;
    }
  }

  int c;
  int line_num = 0;
  int blank_line_pending = 0;
  int current_line_is_empty = 1;

  while ((c = fgetc(file)) != EOF) {
    current_line_is_empty = (c == '\n');

    // Для -b: нумеруем только непустые строки
    if (options->flag_b && !current_line_is_empty && line_num == 0) {
      line_num = 1;
      printf("%6d\t", line_num);
    }

    print_char((char)c, options, &line_num, &blank_line_pending);

    if (c == '\n') {
      if (options->flag_n && !options->flag_b) {
        line_num++;
      }
      current_line_is_empty = 1;
    } else {
      current_line_is_empty = 0;
    }
  }

  if (filename) fclose(file);
  return 0;
}

int cat(int argc, char** argv, options_cat* options) {
  static struct option long_options[] = {
      {"number-nonblank", no_argument, 0, 'b'},
      {"number", no_argument, 0, 'n'},
      {"squeeze-blank", no_argument, 0, 's'},
      {0, 0, 0, 0}};

  int opt;
  while ((opt = getopt_long(argc, argv, "benst", long_options, NULL)) != -1) {
    switch (opt) {
      case 'b':
        options->flag_b = 1;
        break;
      case 'e':
        options->flag_e = 1;
        break;
      case 'n':
        options->flag_n = 1;
        break;
      case 's':
        options->flag_s = 1;
        break;
      case 't':
        options->flag_t = 1;
        break;
      default:
        fprintf(stderr, "Usage: %s [-benst] [file...]\n", argv[0]);
        return 1;
    }
  }

  // Если нет файлов — читаем stdin (но по ТЗ можно пропустить)
  if (optind >= argc) {
    return process_file(NULL, options);
  }

  int ret = 0;
  for (int i = optind; i < argc; i++) {
    ret |= process_file(argv[i], options);
  }
  return ret;
}

int main(int argc, char** argv) {
  options_cat options = {0};
  return cat(argc, argv, &options);
}
