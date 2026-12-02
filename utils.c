#include "push_swap.h"

int str_len(char *s) {
  int len;

  len = 0;
  while (s[len])
    len++;
  return len;
}

int same_str(char *x, char *y) {
  int pos;

  pos = 0;
  while (x[pos] && x[pos] == y[pos])
    pos++;
  return (x[pos] == y[pos]);
}
