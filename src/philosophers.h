#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <sys/time.h>
# include <pthread.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <stdio.h>

typedef struct s_table	t_table;
typedef struct s_queue	t_queue;

typedef struct s_request
{
	int		philo_id;

	long	deadline;
	long	arrival_order;
}		t_request;

typedef struct s_queue
{
	t_request	*requests;

	int			size;
	int			capacity;

	int			prioritize_deadline;
}		t_queue;

typedef struct s_fork
{
	pthread_mutex_t	lock;
	pthread_cond_t	cond;

	long			available_time;

	t_queue			*reservations;
	int				owner_id;
}		t_fork;

typedef struct s_philo
{
	struct s_philo	*next;
	struct s_philo	*prev;

	pthread_t		thread;
	t_fork			fork;
	pthread_mutex_t	race_lock;

	int				time_to_eat;
	int				time_to_sleep;
	int				time_to_think;

	int				nb_meals;
	long			last_meal;

	int				id;

	t_table			*table;
}		t_philo;

typedef struct s_config
{
	int		nb_philos;
	int		time_to_die;
	int		time_to_eat;
	int		time_to_sleep;
	int		time_to_think;
	int		meals_required;
	int		fork_cooldown;

	char	*scheduler;
}		t_config;

typedef struct s_table
{
	t_philo			*head;

	int				size;
	t_config		config;

	int				ongoing;
	struct timeval	start_time;
	long			arrival_counter;

	pthread_t		monitor;

	pthread_mutex_t	printer;
	pthread_mutex_t	start_barrier;
	pthread_mutex_t	race_lock;
}		t_table;

// Table functions
t_table		*create_table(t_config config);
void		remove_philo(t_table *table);
void		setup_table(t_table *table);
void		destroy_table(t_table *table);

// Philosopher functions
void		add_philo(t_table *table);
void		init_philo(t_philo *philo, t_table *table);

// Fork functions
long		get_next_arrival(t_table *table);
int			can_take(t_philo *philo, t_fork *fork);
void		get_forks(t_philo *philo, t_fork **first, t_fork **second);
void		take_fork(t_philo *philo, t_fork *fork);
void		release_fork(t_fork *fork, t_table *table);

// Queue functions
t_queue		*init_queue(int size, int use_edf);
void		push_queue(t_queue *queue, t_request req);
int			pop_queue(t_queue *queue);
t_request	peek_queue(t_queue *heap);

// Heap functions
int			check_heap_priority(t_queue *q, int a, int b);
void		heap_swap(t_queue *q, int a, int b);
void		move_up(t_queue *q, int i);
void		move_down(t_queue *q, int i);

// Parser functions
int			check_input(char **args);
t_config	set_config(char **args);

// Timer functions
long		get_time(t_table *table);
void		sleepy_time(t_table *table, long duration);
void		wait_for_fork(t_philo *philo, t_fork *fork);

// Philosopher behavior functions
void		*eat(void *arg);
void		*nap(void *arg);
void		*think(void *arg);
void		*execute_routine(void *arg);

// Monitor functions
int			check_starvation(t_table *table);
int			check_finished(t_table *table);
void		*monitor(void *args);
void		stop_simulation(t_table *table);

// Threading functions
void		start_threads(t_table *table);
void		join_threads(t_table *table);

// Race protection functions
int			is_ongoing(t_table *table);
void		set_ongoing(t_table *table, int val);

#endif
