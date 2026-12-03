static void	append_node(t_stack *s, t_node *node)
{
	t_node *tail;

	if (s->count == 0)
	{
		s->top = node;
		node->next = node;
		node->prev = node;
	}
	else
	{
		tail = s->top->prev;
		node->prev = tail;
		node->next = s->top;
		tail->next = node;
		s->top->prev = node;
	}
	s->count++;
}




//this ft help us add the number to our stack we need steps to stop at the last node cuz we worked with circular doubly linked list where the last node is point to the first one if we doo != NULL its will loop forever -_-

int add_number(t_ctx *c, int num)
{
	t_node *node;
	t_node *curr;
	int steps;

	curr = c->a.top;
	steps = 0;
	while(steps < c->a.count)
	{
		//count is how many numbers in our list
		if (curr->number == num)
			return (0);
		curr = curr->next;
		steps++;
	}
	node = malloc(sizeof(t_list));
	if (!node)
		return (0);
	node->number = num;
	node->rank = 0;
	append_node(&c->a, node);
	return (1);
}


