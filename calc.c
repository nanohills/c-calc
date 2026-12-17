#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM_LEN 15
#define MAX_TOKENS 100

enum token_type { OPERAND, OPERATOR, PAREN };

typedef struct token {
  char value[MAX_NUM_LEN];
  enum token_type type;
} token;

const char *PROGRAM_NAME;

void error_out(const char *format, ...);

int isnum(char ch);

int isbracket(char ch);

int isop(char ch);

int tokenize(char *string, token tokens_out[]);

int main(int argc, char **argv) {
  PROGRAM_NAME = argv[0];

  if (argc != 2) {
    printf("Usage: %s \"<expression>\"\n", PROGRAM_NAME);
    return 1;
  }

  token tokens[MAX_TOKENS];

  int n_tokens = tokenize(argv[1], tokens);

  return 0;
}

void error_out(const char *format, ...) {
  char buffer[256];

  va_list args;
  va_start(args, format);

  vsnprintf(buffer, sizeof(buffer), format, args);

  va_end(args);

  fprintf(stderr,
          "\033[1;97m"
          "%s: "
          "\033[1;31m"
          "error: "
          "\033[0m"
          "%s",
          PROGRAM_NAME, buffer);
  exit(1);
}

int isnum(char ch) { return (isdigit((unsigned char)ch) || ch == '.'); }

int isbracket(char ch) { return (ch == '(' || ch == ')'); }

int isop(char ch) { return (ch == '+' || ch == '-' || ch == '*' || ch == '/'); }

int tokenize(char *string, token tokens_out[]) {
  int count = 0;

  for (int i = 0; string[i]; i++) {

    if (isspace((unsigned char)string[i])) {
      continue;
    }

    if (count >= MAX_TOKENS) {
      error_out("too many tokens\n");
    }

    if (!(isop(string[i]) || isnum(string[i]) || isbracket(string[i]))) {
      error_out("invalid character found in expression: '%c'\n", string[i]);
    }

    // number
    if (isnum(string[i])) {
      tokens_out[count].type = OPERAND;

      int j = 0;

      int num_decimal_points = 0;
      int num_digits = 0;

      while (isnum(string[i + j])) {
        if (string[i + j] == '.') {
          num_decimal_points++;

          if (num_decimal_points > 1) {
            error_out("too many decimal points\n");
          }

        } else {
          num_digits++;
        }

        tokens_out[count].value[j] = string[i + j];
        j++;

        if (j > MAX_NUM_LEN - 1) {
          error_out("number is too long\n");
        }
      }

      if (num_digits == 0) {
        error_out("expected expression before '.' token\n");
      }

      tokens_out[count].value[j] = '\0';

      i += j - 1;
      count++;
      continue;
    }

    // operator
    tokens_out[count].value[0] = string[i];
    tokens_out[count].value[1] = '\0';
    tokens_out[count].type = isop(string[i]) ? OPERATOR : PAREN;

    count++;
  }

  return count;
}