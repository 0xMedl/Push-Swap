#include "push_swap.h"

/*
					-------sort by ranks represented as bits.-------
for every i-th bit for all ranks:
	1- look at the digit on the bit. If 0: => push to B, otherwise, rotate down
	2- push everything back to A sorted at the i-th bit
	3- go to the next bit. 
*/