#include "s21_cat.h"

#include <string.h>

static int should_print(int ch, const CatFlags *flags, CatState *state);
static void print_number(int ch, const CatFlags *flags, CatState *state);
static void print_symbol(int ch, const CatFlags *flags);
static void print_visible_symbol(int ch);
static void update_state(int ch, CatState *state);

int main(int argc, char *argv[]) {
  CatFlags flags = {0};
  CatState state = {1, 1, 0};

  parse_flags(argc, argv, &flags);

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] != '-') {
      print_file(argv[i], &flags, &state);
    }
  }

  return 0;
}

void parse_flags(int argc, char *argv[], CatFlags *flags) {
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-' && argv[i][1] != '-') {
      for (int j = 1; argv[i][j] != '\0'; j++) {
        if (argv[i][j] == 'n') {
          flags->n = 1;
        } else if (argv[i][j] == 'b') {
          flags->b = 1;
        } else if (argv[i][j] == 's') {
          flags->s = 1;
        } else if (argv[i][j] == 'e') {
          flags->e = 1;
          flags->v = 1;
        } else if (argv[i][j] == 't') {
          flags->t = 1;
          flags->v = 1;
        } else if (argv[i][j] == 'v') {
          flags->v = 1;
        } else if (argv[i][j] == 'E') {
          flags->e = 1;
        } else if (argv[i][j] == 'T') {
          flags->t = 1;
        }
      }
    } else if (strcmp(argv[i], "--number") == 0) {
      flags->n = 1;
    } else if (strcmp(argv[i], "--number-nonblank") == 0) {
      flags->b = 1;
    } else if (strcmp(argv[i], "--squeeze-blank") == 0) {
      flags->s = 1;
    }
  }
}

static int should_print(int ch, const CatFlags *flags, CatState *state) {
  int result = 1;

  if (flags->s && state->new_line && ch == '\n') {
    if (state->previous_blank) {
      result = 0;
    } else {
      state->previous_blank = 1;
    }
  } else if (ch != '\n') {
    state->previous_blank = 0;
  }

  return result;
}

static void print_number(int ch, const CatFlags *flags, CatState *state) {
  if (state->new_line) {
    if (flags->b && ch != '\n') {
      printf("%6d\t", state->line_number);
      state->line_number++;
    } else if (flags->n && !flags->b) {
      printf("%6d\t", state->line_number);
      state->line_number++;
    }
  }
}

static void print_visible_symbol(int ch) {
  if (ch < 32) {
    putchar('^');
    putchar(ch + 64);
  } else if (ch == 127) {
    printf("^?");
  } else {
    putchar(ch);
  }
}

static void print_symbol(int ch, const CatFlags *flags) {
  if (flags->e && ch == '\n') {
    putchar('$');
  }

  if (flags->t && ch == '\t') {
    printf("^I");
  } else if (flags->v && ch != '\n' && ch != '\t') {
    if (ch >= 128) {
      printf("M-");
      ch -= 128;
    }
    print_visible_symbol(ch);
  } else {
    putchar(ch);
  }
}

static void update_state(int ch, CatState *state) {
  if (ch == '\n') {
    state->new_line = 1;
  } else {
    state->new_line = 0;
  }
}

void print_file(const char *filename, const CatFlags *flags, CatState *state) {
  FILE *file = fopen(filename, "r");

  if (file != NULL) {
    int ch;

    while ((ch = fgetc(file)) != EOF) {
      if (should_print(ch, flags, state)) {
        print_number(ch, flags, state);
        print_symbol(ch, flags);
        update_state(ch, state);
      }
    }

    fclose(file);
  } else {
    fprintf(stderr, "s21_cat: %s: No such file or directory\n", filename);
  }
}