#ifndef S21_GREP_H
#define S21_GREP_H

#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER 1024

typedef struct {
  int e;
  int i;
  int v;
  int c;
  int l;
  int n;
  int h;
  int s;
  int f;
  int o;
} GrepFlags;

// Обновленные сигнатуры функций
int parse_flags(int argc, char *argv[], GrepFlags *flags, char *pattern,
                char *file_buffer);
int load_patterns_from_file(const char *filename, char *pattern);
void append_pattern(char *pattern, const char *new_pattern);
int process_files(int argc, char *argv[], GrepFlags *flags,
                  const char *pattern);
int process_file(const char *filename, GrepFlags *flags, const char *pattern,
                 int file_count);
void process_and_count_matches(FILE *file, const char *filename,
                               GrepFlags *flags, const char *pattern,
                               int file_count);
int process_line(const char *line, const char *filename, GrepFlags *flags,
                 regex_t *reg, int line_number, int file_count);
void print_matched_line(const char *line, GrepFlags *flags,
                        const char *filename, int line_number, int file_count);
void print_matching_parts(const char *line, regex_t *reg);
void print_count(const char *filename, int match_count, int file_count,
                 GrepFlags *flags);

#endif  // S21_GREP_H
