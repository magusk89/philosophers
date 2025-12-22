/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads_test.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 00:26:57 by alebarbo          #+#    #+#             */
/*   Updated: 2025/12/22 09:18:01 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

# ifndef N_OF_PHILOS
#  define N_OF_PHILOS 999
# endif

# define ERR_ARGS "Invalid number of arguments\n"
# define ERR_PHILOS "Number of philosophers must be greater than 1\n"
# define ERR_DIE "Time to die must be greater than or equal to 0\n"
# define ERR_EAT "Time to eat must be greater than or equal to 0\n"
# define ERR_SLEEP "Time to sleep must be greater than or equal to 0\n"
# define ERR_MUST "Number of times each philosopher must eat must be greater than or equal to 0\n"
# define ERR_N_OF_PHILOS "Number of philosophers exceeded the standard stack allocation\nPlease recompile the program with the flag -D N_OF_PHILOS=(number of philosophers)\n"
# define ERR_MALLOC "Allocation failed\n"

# define TAKEN_FORK "%ld \x1b[1;33m%d has taken a fork\x1b[0m\n"
# define RELEASE_FORK "%ld \x1b[33m%d has released a fork\x1b[0m\n"
# define EAT_MSG "%ld \x1b[1;32m%d is eating\x1b[0m\n"
# define SLEEP_MSG "%ld \x1b[1;34m%d is sleeping\x1b[0m\n"
# define THINK_MSG "%ld \x1b[1;36m%d is thinking\x1b[0m\n"
# define DEATH_MSG "%ld \x1b[1;31m%d died\x1b[0m\n"
# define FULL_MSG "%ld \x1b[1;35mAll philosophers are full\x1b[0m\n"

typedef struct timeval	t_timeval;
typedef pthread_t		t_pthread;
typedef pthread_mutex_t	t_mutex;
typedef struct 			s_philo
{
	char				*left_fork;
	char				*right_fork;
	t_mutex				*left_handle;
	t_mutex				*right_handle;
	int					title;
	int					n_philos;
	int					to_die;
	int					to_eat;
	int					to_sleep;
	int					must_eat;
	int					has_eaten;
	long int			death_clock;
	long int			famine;
	t_mutex				*grim_reaper;
	char				*death;
	int					*full;
}						t_philo;

void	putting_forks(char *forks, int n_philos)
{
	int		i;

	i = 0;
	while (i < n_philos)
	{
		forks[i] = 0;
		i++;
	}
}

void	alligning_handles(t_mutex *handles, int n_philos)
{
	int		i;

	i = 0;
	while (i < n_philos)
	{
		handles[i].__data.__count = 0;
		handles[i].__data.__elision = 0;
		handles[i].__data.__kind = 0;
		handles[i].__data.__list.__prev = 0;
		handles[i].__data.__list.__next = 0;
		handles[i].__data.__lock = 0;
		handles[i].__data.__nusers = 0;
		handles[i].__data.__owner = 0;
		handles[i].__data.__spins = 0;
		i++;
	}
}

void	calling_grim_reaper(t_mutex *grim_reaper)
{
	grim_reaper->__data.__count = 0;
	grim_reaper->__data.__elision = 0;
	grim_reaper->__data.__kind = 0;
	grim_reaper->__data.__list.__prev = 0;
	grim_reaper->__data.__list.__next = 0;
	grim_reaper->__data.__lock = 0;
	grim_reaper->__data.__nusers = 0;
	grim_reaper->__data.__owner = 0;
	grim_reaper->__data.__spins = 0;
}

int	draw_curtains(int full, t_mutex *handles, t_mutex *grim_reaper, int n_philos)
{
	// int			i;
	t_timeval	time;

	(void) handles;
	(void) grim_reaper;
	// i = 0;
	// while (i < n_philos)
	// {
	// 	pthread_mutex_destroy(&handles[i]);
	// 	i++;
	// }
	// pthread_mutex_destroy(grim_reaper);
	if (full == n_philos)
	{
		gettimeofday(&time, 0);
		printf(FULL_MSG, time.tv_usec / 1000);
	}
	return (0);
}

void	preparing_table(char *forks, t_mutex *handles,
	t_philo *philos, int n_philos)
{
	int		i;

	i = 0;
	while (i < n_philos)
	{
		if (i == 0)
			philos[i].left_fork = &forks[n_philos - 1];
		else
			philos[i].left_fork = &forks[i - 1];
		if (i == 0)
			philos[i].left_handle = &handles[n_philos - 1];
		else
			philos[i].left_handle = &handles[i - 1];
		philos[i].right_fork = &forks[i];
		philos[i].right_handle = &handles[i];
		philos[i].title = i + 1;
		philos[i].n_philos = n_philos;
		i++;
	}
}

void	preparing_scene(int *full, t_philo *philos, char **argv)
{
	int		i;

	i = 0;
	while (i < atoi(argv[1]))
	{
		philos[i].to_die = atoi(argv[2]);
		philos[i].to_eat = atoi(argv[3]);
		philos[i].to_sleep = atoi(argv[4]);
		if (argv[5])
			philos[i].must_eat = atoi(argv[5]);
		else
			philos[i].must_eat = 0;
		philos[i].has_eaten = 0;
		philos[i].death_clock = 0;
		philos[i].famine = 0;
		philos[i].full = full;
		i++;
	}
}

void	preparing_reaper(char *death, t_mutex *grim_reaper, t_philo *philos, int n_philos)
{
	int		i;

	i = 0;
	while (i < n_philos)
	{
		philos[i].grim_reaper = grim_reaper;
		philos[i].death = death;
		i++;
	}
}

int	check_pulse(t_philo *philos)
{
	int		check;

	pthread_mutex_lock(philos->grim_reaper);
	if (*philos->death || (philos->must_eat && *philos->full == philos->n_philos))
		check = 1;
	else
		check = 0;
	pthread_mutex_unlock(philos->grim_reaper);
	return (check);
}

int	check_deaths(t_timeval *death_clock, t_timeval *print_timer, t_philo *philos)
{
	int		check;

	philos->death_clock = death_clock->tv_usec / 1000;
	gettimeofday(death_clock, 0);
	philos->famine += (death_clock->tv_usec / 1000) - philos->death_clock;
	pthread_mutex_lock(philos->grim_reaper);
	// printf("%d entered death lock\n", philos->title);
	check = 0;
	// printf("%ld %ld %ld\n", philos->death_clock, philos->famine, (long int) philos->to_die);
	if (philos->famine >= (long int) philos->to_die)
	{
		*philos->death = 1;
		check = 1;
	}
	else if (*philos->death || (philos->must_eat && *philos->full == philos->n_philos))
		check = 2;
	pthread_mutex_unlock(philos->grim_reaper);
	// printf("%d escaped death lock\n", philos->title);
	// printf("check is %d\n", check);
	if (check == 1)
	{
		gettimeofday(print_timer, 0);
		printf(DEATH_MSG, print_timer->tv_usec / 1000, philos->title);
	}
	return (check);
}

int	picking_left_fork(t_timeval *print_timer, t_philo *philos)
{
	int		tl_fork;

	tl_fork = 0;
	pthread_mutex_lock(philos->left_handle);
	// printf("%d entered left fork lock\n", philos->title);
	if (!*philos->left_fork)
	{
		*philos->left_fork = 1;
		tl_fork = 1;
	}
	pthread_mutex_unlock(philos->left_handle);
	// printf("%d escaped left fork lock\n", philos->title);
	if (tl_fork == 1)
	{
		gettimeofday(print_timer, 0);
		printf(TAKEN_FORK, print_timer->tv_usec / 1000, philos->title);
	}
	return (tl_fork);
}

int	picking_right_fork(t_timeval *print_timer, t_philo *philos)
{
	int		tr_fork;

	tr_fork = 0;
	pthread_mutex_lock(philos->left_handle);
	// printf("%d entered right fork lock\n", philos->title);
	if (!*philos->left_fork)
	{
		*philos->left_fork = 1;
		tr_fork = 1;
	}
	pthread_mutex_unlock(philos->left_handle);
	// printf("%d escaped right fork lock\n", philos->title);
	if (tr_fork == 1)
	{
		gettimeofday(print_timer, 0);
		printf(TAKEN_FORK, print_timer->tv_usec / 1000, philos->title);
	}
	return (tr_fork);
}

void	releasing_left_fork(t_timeval *print_timer, t_philo *philos)
{
	pthread_mutex_lock(philos->left_handle);
	*philos->left_fork = 0;
	pthread_mutex_unlock(philos->left_handle);
	gettimeofday(print_timer, 0);
	printf(RELEASE_FORK, print_timer->tv_usec / 1000, philos->title);
}

void	releasing_right_fork(t_timeval *print_timer, t_philo *philos)
{
	pthread_mutex_lock(philos->right_handle);
	*philos->right_fork = 0;
	pthread_mutex_unlock(philos->right_handle);
	gettimeofday(print_timer, 0);
	printf(RELEASE_FORK, print_timer->tv_usec / 1000, philos->title);
}

void	gluttony(t_philo *philos)
{
	if (philos->must_eat)
		philos->has_eaten += 1;
	pthread_mutex_lock(philos->grim_reaper);
	if (philos->must_eat && philos->has_eaten == philos->must_eat)
		*philos->full += 1;
	pthread_mutex_unlock(philos->grim_reaper);
}

int	eating_act(t_timeval *death_clock, t_timeval *print_timer, t_philo *philos)
{
	char	took_left_fork;
	char	took_right_fork;

	took_left_fork = 0;
	took_right_fork = 0;
	while (!took_left_fork || !took_right_fork)
	{
		if (check_deaths(death_clock, print_timer, philos))
			return (0);
		took_left_fork = picking_left_fork(print_timer, philos);
		// pthread_mutex_lock(philos->left_handle);
		// if (!*philos->left_fork)
		// {
		// 	*philos->left_fork = 1;
		// 	took_left_fork = 1;
		// }
		// pthread_mutex_unlock(philos->left_handle);
		// if (took_left_fork == 1)
		// {
		// 	took_left_fork = 2;
		// 	gettimeofday(print_timer, 0);
		// 	printf(TAKEN_FORK, print_timer->tv_usec / 1000, philos->title);
		// }
		if (check_deaths(death_clock, print_timer, philos))
			return (0);
		took_right_fork = picking_right_fork(print_timer, philos);
		// pthread_mutex_lock(philos->right_handle);
		// if (!*philos->right_fork)
		// {
		// 	*philos->right_fork = 1;
		// 	took_right_fork = 1;
		// }
		// pthread_mutex_unlock(philos->right_handle);
		// if (took_right_fork == 1)
		// {
		// 	took_right_fork = 2;
		// 	gettimeofday(print_timer, 0);
		// 	printf(TAKEN_FORK, print_timer->tv_usec / 1000, philos->title);
		// }
	}
	philos->famine = 0;
	gettimeofday(death_clock, 0);
	gettimeofday(print_timer, 0);
	printf(EAT_MSG, print_timer->tv_usec / 1000, philos->title);
	usleep(philos->to_eat * 1000);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	releasing_left_fork(print_timer, philos);
	// pthread_mutex_lock(philos->left_handle);
	// *philos->left_fork = 0;
	// pthread_mutex_unlock(philos->left_handle);
	// gettimeofday(print_timer, 0);
	// printf(RELEASE_FORK, print_timer->tv_usec / 1000, philos->title);
	releasing_right_fork(print_timer, philos);
	// pthread_mutex_lock(philos->right_handle);
	// *philos->right_fork = 0;
	// pthread_mutex_unlock(philos->right_handle);
	// gettimeofday(print_timer, 0);
	// printf(RELEASE_FORK, print_timer->tv_usec / 1000, philos->title);
	gluttony(philos);
	// if (philos->must_eat)
	// 	philos->has_eaten += 1;
	// pthread_mutex_lock(philos->grim_reaper);
	// if (philos->must_eat && philos->has_eaten == philos->must_eat)
	// 	*philos->full += 1;
	// pthread_mutex_unlock(philos->grim_reaper);
	return (1);
}

int	sleeping_act(t_timeval *death_clock, t_timeval *print_timer, t_philo *philos)
{
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	gettimeofday(print_timer, 0);
	printf(SLEEP_MSG, print_timer->tv_usec / 1000, philos->title);
	usleep(philos->to_sleep * 1000);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	return (1);
}

int	thinking_act(t_timeval *death_clock, t_timeval *print_timer, t_philo *philos)
{
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	gettimeofday(print_timer, 0);
	printf(THINK_MSG, print_timer->tv_usec / 1000, philos->title);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	return (1);
}

void	*philosophers_act(void *philos_actor)
{
	t_timeval	death_clock;
	t_timeval	print_timer;
	t_philo		*philos;

	philos = philos_actor;
	while (1)
	{
		gettimeofday(&death_clock, 0);
		philos->death_clock = death_clock.tv_usec / 1000;
		if (!eating_act(&death_clock, &print_timer, philos))
			break ;
		if (!sleeping_act(&death_clock, &print_timer, philos))
			break ;
		if (!thinking_act(&death_clock, &print_timer, philos))
			break ;
	}
	return (0);
}

int	starting_play(t_philo *philos, int n_philos)
{
	int			i;
	t_pthread	acts[N_OF_PHILOS];

	i = 0;
	while (i < n_philos)
	{
		pthread_create(&acts[i], 0, philosophers_act, &philos[i]);
		i++;
	}
	i = 0;
	while (i < n_philos)
	{
		pthread_detach(acts[i]);
		i++;
	}
	return (0);
}

int	create_philos(t_mutex *handles, t_mutex *grim_reaper, char **argv)
{
	char	forks[N_OF_PHILOS];
	char	death;
	int		full;
	t_philo	philos[N_OF_PHILOS];

	death = 0;
	full = 0;
	putting_forks(forks, atoi(argv[1]));
	alligning_handles(handles, atoi(argv[1]));
	calling_grim_reaper(grim_reaper);
	preparing_table(forks, handles, philos, atoi(argv[1]));
	preparing_scene(&full, philos, argv);
	preparing_reaper(&death, grim_reaper, philos, atoi(argv[1]));
	starting_play(philos, atoi(argv[1]));
	return (draw_curtains(full, handles, grim_reaper, atoi(argv[1])));
}

int	main(int argc, char *argv[])
{
	t_mutex	handles[N_OF_PHILOS];
	t_mutex	grim_reaper;

	if (argc < 5 || argc > 6)
		return (printf(ERR_ARGS));
	if (atoi(argv[1]) < 1)
		return (printf(ERR_PHILOS));
	if (atoi(argv[1]) > N_OF_PHILOS)
		return (printf(ERR_N_OF_PHILOS));
	if (atoi(argv[2]) < 0)
		return (printf(ERR_DIE));
	if (atoi(argv[3]) < 0)
		return (printf(ERR_EAT));
	if (atoi(argv[4]) < 0)
		return (printf(ERR_SLEEP));
	if (argv[5] && atoi(argv[5]) < 0)
		return (printf(ERR_MUST));
	return (create_philos(handles, &grim_reaper, argv));
}
