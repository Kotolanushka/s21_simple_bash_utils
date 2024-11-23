#include "s21_cat.h"

int main(int argc, char *argv[]) {
  CatFlags flags = {0};
  if (parse_flags(argc, argv, &flags)) {
    for (int i = optind; i < argc; i++) {
      handle_file(flags, argv[i]);
    }
  } else {
    fprintf(stderr, "Usage: s21_cat [OPTION]... [FILE]...\n");
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

int parse_flags(int argc, char *argv[], CatFlags *flags) {
  int opt, opt_index = 0;
  int valid_flags = 1;

  static struct option long_options[] = {
      {"show-tabs", no_argument, 0, 't'},
      {"number-nonblank", no_argument, 0, 'b'},
      {"show-ends", no_argument, 0, 'e'},
      {"number", no_argument, 0, 'n'},
      {"squeeze-blank", no_argument, 0, 's'},
      {"show-nonprinting", no_argument, 0, 'v'},
      {"show-tabs-only", no_argument, 0, 'T'},
      {"show-ends-only", no_argument, 0, 'E'},
      {0, 0, 0, 0}};

  while ((opt = getopt_long(argc, argv, "tbensvTE", long_options,
                            &opt_index)) != -1) {
    switch (opt) {
      case 't':
        flags->t = 1;
        flags->v = 1;
        break;
      case 'b':
        flags->b = 1;
        flags->n = 0;
        break;
      case 'e':
        flags->e = 1;
        flags->v = 1;
        break;
      case 'n':
        if (!flags->b) {
          flags->n = 1;
        }
        break;
      case 's':
        flags->s = 1;
        break;
      case 'v':
        flags->v = 1;
        break;
      case 'T':
        flags->t = 1;
        break;
      case 'E':
        flags->e = 1;
        break;
      case '?':  // Недопустимый флаг
        fprintf(stderr, "Error: Invalid flag '%s'\n", argv[optind - 1]);
        fprintf(stderr, "Valid flags: -t, -b, -e, -n, -s, -v, -T, -E\n");
        valid_flags = 0;
        break;
      default:
        valid_flags = 0;
        break;
    }
  }

  return valid_flags;
}

void handle_file(CatFlags flags, const char *filename) {
  FILE *file = fopen(filename, "r");
  if (file) {
    process_file(file, flags);
    fclose(file);
  } else {
    fprintf(stderr, "Error: Could not open file '%s': %s\n", filename,
            strerror(errno));
  }
}

void process_file(FILE *file, CatFlags flags) {
  int current_char, prev_char = '\n';
  int blank_count = 0;
  int line_number = 0;

  while ((current_char = fgetc(file)) != EOF) {
    if (flags.s && current_char == '\n' && prev_char == '\n') {
      blank_count++;
      if (blank_count > 1) continue;
    } else {
      blank_count = 0;
    }

    if (prev_char == '\n' && (flags.n || (flags.b && current_char != '\n'))) {
      printf("%6d\t", ++line_number);
    }

    if (flags.t && current_char == '\t') {
      printf("^I");
      current_char = 0;
    }

    if (flags.e && current_char == '\n') {
      printf("$");
    }

    if (flags.v && current_char != 0) {
      if ((current_char < 32 && current_char != '\n' && current_char != '\t') ||
          current_char == 127) {
        printf("^%c", (current_char == 127) ? '?' : current_char + 64);
      } else {
        putchar(current_char);
      }
    } else if (current_char != 0) {
      putchar(current_char);
    }

    prev_char = current_char;
  }
}
