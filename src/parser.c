#include "philosophers.h"

static int	is_digit(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	check_values(char **args)
{
	int	i;

	i = 1;
	while (i < 8)
	{
		if (!is_digit(args[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	check_ranges(char **args)
{
	int	i;

	if (atoi(args[1]) < 1 || atoi(args[1]) > 200)
		return (0);
	i = 2;
	while (i < 8)
	{
		if (atoi(args[i]) < 0)
			return (0);
		i++;
	}
	if (strcmp(args[8], "fifo") && strcmp(args[8], "edf"))
		return (0);
	return (1);
}

int	check_input(char **args)
{
	return (check_values(args) && check_ranges(args));
}

t_config	set_config(char **args)
{
	t_config	config;

	config.nb_philos = atoi(args[1]);
	config.time_to_die = atoi(args[2]);
	config.time_to_eat = atoi(args[3]) * 1000;
	config.time_to_sleep = atoi(args[4]) * 1000;
	config.time_to_think = atoi(args[5]) * 1000;
	config.meals_required = atoi(args[6]);
	config.fork_cooldown = atoi(args[7]);
	config.scheduler = args[8];
	return (config);
}
