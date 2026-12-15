#include "philosophers.h"

t_queue	*init_queue(int size, int use_edf)
{
	t_queue	*queue;

	queue = malloc(sizeof(t_queue));
	if (!queue)
		return (NULL);
	queue->requests = malloc(sizeof(t_request) * (size + 1));
	if (!queue->requests)
	{
		free(queue);
		return (NULL);
	}
	queue->size = 0;
	queue->capacity = size;
	queue->prioritize_deadline = use_edf;
	return (queue);
}

void	push_queue(t_queue *queue, t_request req)
{
	if (queue->size >= queue->capacity)
		return ;
	queue->requests[queue->size++] = req;
	move_up(queue, queue->size - 1);
}

int	pop_queue(t_queue *queue)
{
	int	id;

	if (queue->size == 0)
		return (-1);
	id = queue->requests[0].philo_id;
	queue->requests[0] = queue->requests[--queue->size];
	move_down(queue, 0);
	return (id);
}

t_request	peek_queue(t_queue *heap)
{
	t_request	empty;

	if (!heap || heap->size == 0)
	{
		empty.philo_id = -1;
		empty.arrival_order = 0;
		empty.deadline = 0;
		return (empty);
	}
	return (heap->requests[0]);
}
