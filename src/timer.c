#include "philosophers.h"

static struct timespec	calculate_timestamp(long wait_ms)
{
	struct timeval	tv;
	struct timespec	timer;
	long			extra_ns;

	gettimeofday(&tv, NULL);
	extra_ns = (tv.tv_usec * 1000L) + ((wait_ms % 1000) * 1000000L);
	timer.tv_sec = tv.tv_sec + (wait_ms / 1000) + (extra_ns / 1000000000L);
	timer.tv_nsec = extra_ns % 1000000000L;
	return (timer);
}

long	get_time(t_table *table)
{
	struct timeval	start_time;
	struct timeval	current_time;
	long			seconds;
	long			useconds;

	start_time = table->start_time;
	gettimeofday(&current_time, NULL);
	seconds = current_time.tv_sec - start_time.tv_sec;
	useconds = current_time.tv_usec - start_time.tv_usec;
	return ((seconds * 1000) + (useconds / 1000));
}

void	sleepy_time(t_table *table, long duration)
{
	long	start;
	long	time_ms;

	start = get_time(table);
	time_ms = duration / 1000;
	while ((get_time(table) - start) < time_ms && is_ongoing(table))
		usleep(500);
}

void	wait_for_fork(t_philo *philo, t_fork *fork)
{
	long			now;
	long			wait_ms;
	struct timespec	timer;

	while (!can_take(philo, fork) && is_ongoing(philo->table))
	{
		now = get_time(philo->table);
		if (fork->available_time > now)
		{
			wait_ms = fork->available_time - now + 1;
			timer = calculate_timestamp(wait_ms);
			pthread_cond_timedwait(&fork->cond, &fork->lock, &timer);
			pthread_cond_broadcast(&fork->cond);
		}
		else
			pthread_cond_wait(&fork->cond, &fork->lock);
	}
}
