#include "philosophers.h"

static void	launch_threads(t_table *table)
{
	pthread_mutex_init(&table->start_barrier, NULL);
	pthread_mutex_lock(&table->start_barrier);
	start_threads(table);
	gettimeofday(&table->start_time, NULL);
	pthread_mutex_unlock(&table->start_barrier);
	join_threads(table);
}

static void	run_simulation(char **args)
{
	t_table		*table;
	t_config	config;

	config = set_config(args);
	table = create_table(config);
	setup_table(table);
	launch_threads(table);
	destroy_table(table);
	free(table);
}

int	main(int argc, char **argv)
{
	if (argc != 9)
	{
		fprintf(stderr, "Error\n");
		return (1);
	}
	if (!check_input(argv))
	{
		fprintf(stderr, "Error\n");
		return (1);
	}
	run_simulation(argv);
	return (0);
}
