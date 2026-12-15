#include "philosophers.h"

int	check_starvation(t_table *table)
{
	t_philo	*philo;
	long	elapsed;
	long	last_meal;
	int		i;

	philo = table->head;
	i = 0;
	while (i++ < table->size)
	{
		pthread_mutex_lock(&philo->race_lock);
		last_meal = philo->last_meal;
		pthread_mutex_unlock(&philo->race_lock);
		elapsed = get_time(table) - last_meal;
		if (elapsed > table->config.time_to_die)
			return (philo->id);
		philo = philo->next;
	}
	return (0);
}

int	check_finished(t_table *table)
{
	t_philo	*philo;
	int		nb_meals;
	int		i;

	philo = table->head;
	i = 0;
	while (i++ < table->size)
	{
		pthread_mutex_lock(&philo->race_lock);
		nb_meals = philo->nb_meals;
		pthread_mutex_unlock(&philo->race_lock);
		if (nb_meals < table->config.meals_required)
			return (0);
		philo = philo->next;
	}
	return (1);
}

void	*monitor(void *args)
{
	t_table	*table;
	int		is_dead;

	table = (t_table *)args;
	pthread_mutex_lock(&table->start_barrier);
	pthread_mutex_unlock(&table->start_barrier);
	while (is_ongoing(table))
	{
		is_dead = check_starvation(table);
		if (is_dead)
		{
			pthread_mutex_lock(&table->printer);
			printf("%ld %d died\n", get_time(table), is_dead);
			pthread_mutex_unlock(&table->printer);
			stop_simulation(table);
			return (NULL);
		}
		if (check_finished(table))
		{
			stop_simulation(table);
			return (NULL);
		}
		usleep(500);
	}
	return (NULL);
}

void	stop_simulation(t_table *table)
{
	t_philo	*current;
	int		i;

	set_ongoing(table, 0);
	current = table->head;
	i = 0;
	while (i < table->size)
	{
		pthread_mutex_lock(&current->fork.lock);
		pthread_cond_broadcast(&current->fork.cond);
		pthread_mutex_unlock(&current->fork.lock);
		current = current->next;
		i++;
	}
}
