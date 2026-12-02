#include "push_swap.h"

int	set_flag(t_ctx *c, char *flag)
{
	if (same_str(flag, "--bench"))
		c->bench = 1;
}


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
