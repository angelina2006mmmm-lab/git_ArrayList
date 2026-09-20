#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdio.h>

typedef struct {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
} CatFlags;

typedef struct {
  int line_number;
  int new_line;
  int previous_blank;
} CatState;

void parse_flags(int argc, char* argv[], CatFlags* flags);
void print_file(const char* filename, const CatFlags* flags, CatState* state);

#endif