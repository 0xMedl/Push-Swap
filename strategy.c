#include "push_swap.h"

//this ft we choose the method if we have the default one based on disrder (ADAPTIVE)
void choose_method(t_ctx *c)
{
	c->method = c->strategy;
	if (c->strategy != ADAPTIVE)
		return ;
	if (c->a.count <= 5 || c->disorder < 0.2)
		c->method = SIMPLE;
	else if (c->disorder < 0.5)
			c->method = MEDIUM;
	else
		c->method = COMPLEX;
}
