#include "philosophers.h"

int	check_heap_priority(t_queue *q, int a, int b)
{
	if (q->prioritize_deadline)
		return (q->requests[a].deadline < q->requests[b].deadline);
	return (q->requests[a].arrival_order < q->requests[b].arrival_order);
}

void	heap_swap(t_queue *q, int a, int b)
{
	t_request	tmp;

	tmp = q->requests[a];
	q->requests[a] = q->requests[b];
	q->requests[b] = tmp;
}

void	move_up(t_queue *q, int i)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!check_heap_priority(q, i, parent))
			break ;
		heap_swap(q, i, parent);
		i = parent;
	}
}

void	move_down(t_queue *q, int i)
{
	int	best;
	int	left;
	int	right;

	while (1)
	{
		best = i;
		left = 2 * i + 1;
		right = 2 * i + 2;
		if (left < q->size && check_heap_priority(q, left, best))
			best = left;
		if (right < q->size && check_heap_priority(q, right, best))
			best = right;
		if (best == i)
			break ;
		heap_swap(q, i, best);
		i = best;
	}
}
