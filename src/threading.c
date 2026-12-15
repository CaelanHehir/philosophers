#include "philosophers.h"

void	start_threads(t_table *table)
{
	t_philo	*current;
	int		i;

	current = table->head;
	i = 0;
	while (i < table->size)
	{
		pthread_create(&current->thread, NULL, execute_routine, current);
		current = current->next;
		i++;
	}
	pthread_create(&table->monitor, NULL, monitor, table);
}

void	join_threads(t_table *table)
{
	t_philo	*current;
	int		i;

	current = table->head;
	i = 0;
	while (i < table->size)
	{
		pthread_join(current->thread, NULL);
		current = current->next;
		i++;
	}
	pthread_join(table->monitor, NULL);
}
