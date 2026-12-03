#ifndef PUSH_SWAP_H
#define PUSH_SWAP_H

#include <stdlib.h>
#include <unistd.h>

// based one the disorder if (discorder < 0.5 == selection ) (disorder = 0.5 ==
// chunk sort) (disorder > 0.5 == Radix)
#define ADAPTIVE 0
// selection sort
#define SIMPLE 1
// chunk sort
#define MEDIUM 2
// radix sort
#define COMPLEX 3
// turk got removed because its On^2 so we will use radix

// our circular doubly linked list
typedef struct s_node {
  int number;
  int rank;
  struct s_node *next;
  struct s_node *prev;
} t_node;

// pointer to the top of the stack and count of how much we have in the stack
// now
typedef struct s_stack {
  t_node *top;
  int count;
} t_stack;

// indicate moves and total of them all combined
typedef struct s_moves {
  int sa;
  int sb;
  int ss;
  int pa;
  int pb;
  int ra;
  int rb;
  int rr;
  int rra;
  int rrb;
  int rrr;
  int total;
} t_moves;

// context included all informations
typedef struct s_ctx {
  t_stack a;
  t_stack b;
  t_moves moves;
  double disorder;
  char *name;
  char *big_o;
  int bench;
  int strategy;
  int method;
} t_ctx;

#endif
