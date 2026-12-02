#include "push_swap.h"

//ft parse each flag and see if it in the input just check and assign its flag that we will work with it

static int	set_flag(t_ctx *c, char *flag)
{
	if (same_str(flag, "--bench"))
		c->bench = 1;
	else if (same_str(flag, "--simple"))
		c->strategy = SIMPLE;
	else if (same_str(flag , "--medium"))
		c->strategy = MEDIUM;
	else if (same_str(flag , "--complex"))
		c->strategy = COMPLEX;
	else if (same_str(flag , "--adaptive"))
		c->strategy = ADAPTIVE;
	else
		return 0;
	return 1;
}

static int parce_arg(t_ctx *c, char *s)
{
	int num;
	int found;

	found = 0;
	while(*s)
	{

	}
}


//read the arguments and check if its match using helper ft named set flag
int	read_args(t_ctx *c, int argc, char **argv)
{
	int arg;

	arg = 1;
	while(arg < argc)
	{
		if (argv[arg][0] == '-' && argv[arg][1] == '-')
		{
			if (!set_flag(c, argv[arg]))
				return 0;
		}
		else if (!parce_arg(c, argv[arg]))
			return 0;
		arg++;
	}
	return 1;
}
