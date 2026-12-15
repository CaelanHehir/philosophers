#include "philosophers.h"

t_table	*create_table(t_config config)
{
	t_table	*table;

	table = malloc(sizeof(t_table));
	if (!table)
		return (NULL);
	table->head = NULL;
	table->size = 0;
	table->ongoing = 1;
	table->config = config;
	table->arrival_counter = 0;
	pthread_mutex_init(&table->race_lock, NULL);
	pthread_mutex_init(&table->printer, NULL);
	return (table);
}

void	remove_philo(t_table *table)
{
	t_philo	*banished;

	if (!table || table->size == 0)
		return ;
	if (table->size == 1)
	{
		free(table->head);
		table->head = NULL;
		table->size = 0;
		return ;
	}
	banished = table->head->prev;
	banished->next->prev = banished->prev;
	banished->prev->next = banished->next;
	table->size--;
	free(banished);
}

void	setup_table(t_table *table)
{
	t_philo	*current;
	int		i;

	i = 0;
	while (i++ < table->config.nb_philos)
	{
		add_philo(table);
		current = table->head->prev;
		init_philo(current, table);
	}
}

void	destroy_table(t_table *table)
{
	t_philo	*reaper;
	t_philo	*target;
	int		i;

	if (!table)
		return ;
	reaper = table->head;
	i = 0;
	while (i++ < table->size)
	{
		target = reaper;
		reaper = reaper->next;
		pthread_mutex_destroy(&target->fork.lock);
		pthread_mutex_destroy(&target->race_lock);
		pthread_cond_destroy(&target->fork.cond);
		if (target->fork.reservations)
		{
			free(target->fork.reservations->requests);
			free(target->fork.reservations);
		}
		free(target);
	}
	pthread_mutex_destroy(&table->race_lock);
	pthread_mutex_destroy(&table->printer);
	pthread_mutex_destroy(&table->start_barrier);
}
