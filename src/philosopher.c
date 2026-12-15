#include "philosophers.h"

void	add_philo(t_table *table)
{
	t_philo	*new;

	new = malloc(sizeof(t_philo));
	if (!table || !new)
		return ;
	table->size++;
	new->id = table->size;
	if (table->head == NULL)
	{
		new->next = new;
		new->prev = new;
		table->head = new;
	}
	else
	{
		new->next = table->head;
		new->prev = table->head->prev;
		table->head->prev->next = new;
		table->head->prev = new;
	}
}

void	init_philo(t_philo *philo, t_table *table)
{
	int	use_edf;

	philo->nb_meals = 0;
	philo->last_meal = 0;
	philo->time_to_eat = table->config.time_to_eat;
	philo->time_to_sleep = table->config.time_to_sleep;
	philo->time_to_think = table->config.time_to_think;
	philo->table = table;
	pthread_mutex_init(&philo->fork.lock, NULL);
	pthread_mutex_init(&philo->race_lock, NULL);
	pthread_cond_init(&philo->fork.cond, NULL);
	philo->fork.owner_id = -1;
	philo->fork.available_time = 0;
	use_edf = (strcmp(table->config.scheduler, "edf") == 0);
	philo->fork.reservations = init_queue(table->config.nb_philos, use_edf);
}
