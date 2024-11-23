#ifndef S21_CAT_H
#define S21_CAT_H

#include <errno.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
} CatFlags;

int parse_flags(int argc, char *argv[], CatFlags *flags);
void handle_file(CatFlags flags, const char *filename);
void process_file(FILE *file, CatFlags flags);

#endif  // S21_CAT_H
