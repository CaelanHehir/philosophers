#include "philosophers.h"

static void	eat_helper(t_philo *philo, t_fork *fork1, t_fork *fork2)
{
	t_table	*table;

	table = philo->table;
	pthread_mutex_lock(&philo->race_lock);
	philo->last_meal = get_time(table);
	pthread_mutex_unlock(&philo->race_lock);
	pthread_mutex_lock(&table->printer);
	if (is_ongoing(table))
		printf("%ld %d is eating\n",
			philo->last_meal, philo->id);
	pthread_mutex_unlock(&table->printer);
	sleepy_time(table, philo->time_to_eat);
	release_fork(fork1, table);
	release_fork(fork2, table);
	pthread_mutex_lock(&philo->race_lock);
	philo->nb_meals++;
	pthread_mutex_unlock(&philo->race_lock);
}

void	*eat(void *arg)
{
	t_philo	*philo;
	t_table	*table;
	t_fork	*fork1;
	t_fork	*fork2;

	philo = (t_philo *)arg;
	table = philo->table;
	get_forks(philo, &fork1, &fork2);
	take_fork(philo, fork1);
	if (!is_ongoing(table))
		return (NULL);
	take_fork(philo, fork2);
	if (!is_ongoing(table))
	{
		release_fork(fork1, table);
		return (NULL);
	}
	eat_helper(philo, fork1, fork2);
	return (NULL);
}

void	*nap(void *arg)
{
	t_table	*table;
	t_philo	*philo;

	philo = (t_philo *)arg;
	table = philo->table;
	pthread_mutex_lock(&table->printer);
	if (is_ongoing(table))
		printf("%ld %d is sleeping\n", get_time(table), philo->id);
	pthread_mutex_unlock(&table->printer);
	sleepy_time(table, table->config.time_to_sleep);
	return (NULL);
}

void	*think(void *arg)
{
	t_table	*table;
	t_philo	*philo;

	philo = (t_philo *)arg;
	table = philo->table;
	pthread_mutex_lock(&table->printer);
	if (is_ongoing(table))
		printf("%ld %d is thinking\n", get_time(table), philo->id);
	pthread_mutex_unlock(&table->printer);
	sleepy_time(table, table->config.time_to_think);
	return (NULL);
}

void	*execute_routine(void *arg)
{
	t_table	*table;
	t_philo	*philo;

	philo = (t_philo *)arg;
	table = philo->table;
	pthread_mutex_lock(&table->start_barrier);
	pthread_mutex_unlock(&table->start_barrier);
	while (is_ongoing(table))
	{
		eat(arg);
		if (!is_ongoing(table))
			return (NULL);
		nap(arg);
		if (!is_ongoing(table))
			return (NULL);
		think(arg);
	}
	return (NULL);
}
