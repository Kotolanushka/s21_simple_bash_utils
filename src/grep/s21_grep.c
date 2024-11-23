#include "s21_grep.h"

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: s21_grep [OPTION]... PATTERN [FILE]...\n");
    return EXIT_FAILURE;
  }

  GrepFlags flags = {0};
  char pattern[BUFFER] = {0};
  char file_buffer[BUFFER] = {0};

  if (!parse_flags(argc, argv, &flags, pattern, file_buffer)) {
    fprintf(stderr, "Error: Invalid flags or arguments.\n");
    return EXIT_FAILURE;
  }

  int result = process_files(argc, argv, &flags, pattern);
  if (result != 0) {
    fprintf(stderr, "Error: Some files could not be processed.\n");
  }

  return result;
}

int parse_flags(int argc, char *argv[], GrepFlags *flags, char *pattern,
                char *file_buffer) {
  int opt;
  while ((opt = getopt(argc, argv, "e:ivclnhsf:o")) != -1) {
    switch (opt) {
      case 'e':
        flags->e = 1;
        append_pattern(pattern, optarg);
        break;
      case 'i':
        flags->i = 1;
        break;
      case 'v':
        flags->v = 1;
        break;
      case 'c':
        flags->c = 1;
        break;
      case 'l':
        flags->l = 1;
        break;
      case 'n':
        flags->n = 1;
        break;
      case 'h':
        flags->h = 1;
        break;
      case 's':
        flags->s = 1;
        break;
      case 'f':
        flags->f = 1;
        snprintf(file_buffer, BUFFER, "%s", optarg);
        break;
      case 'o':
        flags->o = 1;
        break;
      default:
        return 0;  // Ошибка флага
    }
  }

  if (flags->f && !load_patterns_from_file(file_buffer, pattern)) {
    if (!flags->s)
      fprintf(stderr, "Could not open pattern file: %s\n", file_buffer);
    return 0;
  }

  if (!flags->e && !flags->f) {
    if (optind < argc) {
      append_pattern(pattern, argv[optind]);
      optind++;
    } else {
      fprintf(stderr, "No pattern specified\n");
      return 0;
    }
  }

  return 1;  // Успех
}

int load_patterns_from_file(const char *filename, char *pattern) {
  FILE *file = fopen(filename, "r");
  if (!file) return 0;

  char buffer[BUFFER];
  while (fgets(buffer, BUFFER, file)) {
    buffer[strcspn(buffer, "\n")] = '\0';
    append_pattern(pattern, buffer);
  }
  fclose(file);
  return 1;
}

void append_pattern(char *pattern, const char *new_pattern) {
  if (strlen(pattern) > 0) strcat(pattern, "|");
  strcat(pattern, new_pattern);
}

int process_files(int argc, char *argv[], GrepFlags *flags,
                  const char *pattern) {
  int status = 0;
  for (int i = optind; i < argc; i++) {
    if (!process_file(argv[i], flags, pattern, argc - optind)) {
      status = 1;
    }
  }
  return status;
}

int process_file(const char *filename, GrepFlags *flags, const char *pattern,
                 int file_count) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    if (!flags->s)
      fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
    return 0;
  }
  process_and_count_matches(file, filename, flags, pattern, file_count);
  fclose(file);
  return 1;
}

void process_and_count_matches(FILE *file, const char *filename,
                               GrepFlags *flags, const char *pattern,
                               int file_count) {
  regex_t reg;
  if (regcomp(&reg, pattern, REG_EXTENDED | (flags->i ? REG_ICASE : 0)) != 0) {
    fprintf(stderr, "Failed to compile regex\n");
    return;
  }

  char line[BUFFER];
  int line_number = 0, match_count = 0;

  while (fgets(line, BUFFER, file)) {
    line_number++;
    if (process_line(line, filename, flags, &reg, line_number, file_count)) {
      match_count++;
      if (flags->l) break;
    }
  }

  if (flags->c) print_count(filename, match_count, file_count, flags);
  if (flags->l && match_count) printf("%s\n", filename);

  regfree(&reg);
}

int process_line(const char *line, const char *filename, GrepFlags *flags,
                 regex_t *reg, int line_number, int file_count) {
  int match = regexec(reg, line, 0, NULL, 0);
  int should_print = (match == 0) != flags->v;

  if (should_print && !flags->c && !flags->l) {
    if (flags->o) {
      regmatch_t match;
      const char *ptr = line;
      while (regexec(reg, ptr, 1, &match, 0) == 0) {
        printf("%.*s\n", (int)(match.rm_eo - match.rm_so), ptr + match.rm_so);
        ptr += match.rm_eo;  // Смещение указателя
      }
    } else {
      print_matched_line(line, flags, filename, line_number, file_count);
    }
  }

  return should_print;
}

void print_matched_line(const char *line, GrepFlags *flags,
                        const char *filename, int line_number, int file_count) {
  if (!flags->h && file_count > 1) printf("%s:", filename);
  if (flags->n) printf("%d:", line_number);
  if (flags->o) {
    regex_t reg;
    regcomp(&reg, line, REG_EXTENDED | (flags->i ? REG_ICASE : 0));
    print_matching_parts(line, &reg);
    regfree(&reg);
  } else {
    printf("%s", line);
  }
}

void print_matching_parts(const char *line, regex_t *reg) {
  regmatch_t match;
  const char *ptr = line;
  while (regexec(reg, ptr, 1, &match, 0) == 0) {
    printf("%.*s\n", (int)(match.rm_eo - match.rm_so), ptr + match.rm_so);
    ptr += match.rm_eo;
  }
}

void print_count(const char *filename, int match_count, int file_count,
                 GrepFlags *flags) {
  if (file_count > 1 && !flags->h) printf("%s:", filename);
  printf("%d\n", match_count);
}
