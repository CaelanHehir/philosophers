#include "philosophers.h"

long	get_next_arrival(t_table *table)
{
	long	val;

	pthread_mutex_lock(&table->race_lock);
	val = table->arrival_counter++;
	pthread_mutex_unlock(&table->race_lock);
	return (val);
}

int	can_take(t_philo *philo, t_fork *fork)
{
	t_request	top;
	long		now;

	top = peek_queue(fork->reservations);
	now = get_time(philo->table);
	if (top.philo_id != philo->id)
		return (0);
	if (fork->owner_id != -1)
		return (0);
	if (now < fork->available_time)
		return (0);
	return (1);
}

void	get_forks(t_philo *philo, t_fork **first, t_fork **second)
{
	if (philo->id < philo->prev->id)
	{
		*first = &philo->fork;
		*second = &philo->prev->fork;
	}
	else
	{
		*first = &philo->prev->fork;
		*second = &philo->fork;
	}
}

void	take_fork(t_philo *philo, t_fork *fork)
{
	t_request	request;

	request.philo_id = philo->id;
	request.arrival_order = get_next_arrival(philo->table);
	request.deadline = philo->last_meal
		+ philo->table->config.time_to_die;
	pthread_mutex_lock(&fork->lock);
	push_queue(fork->reservations, request);
	wait_for_fork(philo, fork);
	if (!is_ongoing(philo->table))
	{
		pthread_mutex_unlock(&fork->lock);
		return ;
	}
	pop_queue(fork->reservations);
	fork->owner_id = philo->id;
	pthread_mutex_lock(&philo->table->printer);
	printf("%ld %d has taken a fork\n",
		get_time(philo->table), philo->id);
	pthread_mutex_unlock(&philo->table->printer);
	pthread_mutex_unlock(&fork->lock);
}

void	release_fork(t_fork *fork, t_table *table)
{
	pthread_mutex_lock(&fork->lock);
	fork->owner_id = -1;
	fork->available_time = get_time(table)
		+ table->config.fork_cooldown;
	pthread_cond_broadcast(&fork->cond);
	pthread_mutex_unlock(&fork->lock);
}
