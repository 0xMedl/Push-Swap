#include "push_swap.h"
#include <unistd.h>

int ft_strlen(char *s) {
  int i = 0;
  while (s[i])
    i++;
  return i;
}

void put_str(int fd, char *s) { write(fd, s, ft_strlen(s)); }

void put_nbr(int fd, int n) {
  int digit;
  if (n >= 10)
    put_nbr(fd, n / 10);
  digit = '0' + n % 10;
  write(fd, &digit, 1);
}

void put_percent(int fd, double disorder) {
  int left;

  left = (int)(disorder * 10000.0 + 0.5);
  put_nbr(fd, left / 100);
  put_str(fd, ".");
  if (left % 100 < 10)
    put_str(fd, "0");
  put_nbr(fd, left % 100);
  put_str(fd, "%\n");
}
