#include "philosophers.h"

int	is_ongoing(t_table *table)
{
	int	val;

	pthread_mutex_lock(&table->race_lock);
	val = table->ongoing;
	pthread_mutex_unlock(&table->race_lock);
	return (val);
}

void	set_ongoing(t_table *table, int val)
{
	pthread_mutex_lock(&table->race_lock);
	table->ongoing = val;
	pthread_mutex_unlock(&table->race_lock);
}
