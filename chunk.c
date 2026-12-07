#include "push_swap.h"

// count the windpw size of the chunk
int window_size(int count) {
  int root;

  root = 1;
  while ((root + 1) * (root + 1) <= count)
    root++;
  return (root + root / 2);
}
