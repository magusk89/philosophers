# ifndef N_OF_PHILOS
#  define N_OF_PHILOS 999
# endif

# define ERR_ARGS "Invalid number of arguments\n"
# define ERR_PHILOS "Number of philosophers must be greater than 1\n"
# define ERR_DIE "Time to die must be greater than or equal to 0\n"
# define ERR_EAT "Time to eat must be greater than or equal to 0\n"
# define ERR_SLEEP "Time to sleep must be greater than or equal to 0\n"
# define ERR_MUST_1 "Number of times each philosopher "
# define ERR_MUST_2 "must eat must be greater than or equal to 0\n"
# define ERR_N_PHILOS_1 "Number of philosophers exceeded the standard "
# define ERR_N_PHILOS_2 "stack allocation\nPlease recompile the program "
# define ERR_N_PHILOS_3 "with the flag -D N_OF_PHILOS=(nº of philosophers)\n"
# define ERR_MALLOC "Allocation failed\n"

# define TAKEN_FORK "%ld \x1b[1;33m%d has taken a fork\x1b[0m\n"
# define RELEASE_FORK "%ld \x1b[33m%d has released a fork\x1b[0m\n"
# define EAT_MSG "%ld \x1b[1;32m%d is eating\x1b[0m\n"
# define SLEEP_MSG "%ld \x1b[1;34m%d is sleeping\x1b[0m\n"
# define THINK_MSG "%ld \x1b[1;36m%d is thinking\x1b[0m\n"
# define DEATH_MSG "%ld \x1b[1;31m%d died\x1b[0m\n"
# define FULL_MSG "%ld \x1b[1;35mAll philosophers are full\x1b[0m\n"

# include <pthread.h>
# include <semaphore.h>
# include <fcntl.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <signal.h>
# include <sys/time.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

typedef struct timeval	t_time;
typedef pid_t			t_pid;
typedef sem_t			t_sem;
typedef struct s_philo
{
	t_sem				*forks;
	int					title;
	int					n_philos;
	int					to_die;
	int					to_eat;
	int					to_sleep;
	int					must_eat;
	int					has_eaten;
	long int			death_clock;
	long int			famine;
	t_sem				*grim_reaper;
	char				*death;
	int					*full;
	t_sem				*narrator;
}						t_philo;

static void	check_whitespace(const char *nptr, int *i, int *sign)
{
	while (nptr[*i] == '+' || nptr[*i] == '-'
		|| nptr[*i] == ' ' || (nptr[*i] >= '\t' && nptr[*i] <= '\r'))
	{
		if (nptr[*i] == '+')
		{
			*i += 1;
			break ;
		}
		if (nptr[*i] == '-')
		{
			*sign = -1;
			*i += 1;
			break ;
		}
		*i += 1;
	}
}

int	ft_atoi(const char *nptr)
{
	int		res;
	int		sign;
	int		i;

	res = 0;
	sign = 1;
	i = 0;
	check_whitespace(nptr, &i, &sign);
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		res = (res * 10) + (nptr[i] - '0');
		i++;
	}
	return (res * sign);
}

void	forks_narrator_reaper(t_sem **narrator, t_sem **grim_reaper,
	t_sem **forks, int n_philos)
{
	*narrator = sem_open("/narrator", O_CREAT, S_IRWXU | S_IRWXG | S_IRWXO, 1);
	*grim_reaper = sem_open("/reaper", O_CREAT, S_IRWXU | S_IRWXG | S_IRWXO, 1);
	*forks = sem_open("/forks", O_CREAT, S_IRWXU | S_IRWXG | S_IRWXO,
		n_philos);
}

void	preparing_table(t_sem *forks, t_philo *philos, int n_philos)
{
	int		i;

	i = 0;
	while (i < n_philos)
	{
		philos[i].forks = forks;
		philos[i].title = i + 1;
		philos[i].n_philos = n_philos;
		i++;
	}
}

void	preparing_scene(int *full, t_sem *narrator,
	t_philo *philos, char **argv)
{
	int		i;

	i = 0;
	while (i < ft_atoi(argv[1]))
	{
		philos[i].to_die = ft_atoi(argv[2]);
		philos[i].to_eat = ft_atoi(argv[3]);
		philos[i].to_sleep = ft_atoi(argv[4]);
		if (argv[5])
			philos[i].must_eat = ft_atoi(argv[5]);
		else
			philos[i].must_eat = 0;
		philos[i].has_eaten = 0;
		philos[i].death_clock = 0;
		philos[i].famine = 0;
		philos[i].full = full;
		philos[i].narrator = narrator;
		i++;
	}
}

void	preparing_reaper(char *death, t_sem *grim_reaper,
	t_philo *philos, int n_philos)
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

static int	draw_curtains(t_sem *forks, t_sem *grim_reaper, t_sem *narrator)
{
	sem_close(forks);
	sem_close(grim_reaper);
	sem_close(narrator);
	sem_unlink("/forks");
	sem_unlink("/grim_reaper");
	sem_unlink("/narrator");
	return (0);
}

static void	check_clock(t_time *death_clock, t_philo *philos)
{
	philos->death_clock = death_clock->tv_usec / 1000;
	gettimeofday(death_clock, 0);
	if (death_clock->tv_usec / 1000 < philos->death_clock)
		philos->famine += ((1000 - philos->death_clock)
				+ (death_clock->tv_usec / 1000));
	else
		philos->famine += (death_clock->tv_usec / 1000) - philos->death_clock;
}

static void	print_death(t_time *print_timer, t_philo *philos)
{
	sem_wait(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(DEATH_MSG, print_timer->tv_usec / 1000, philos->title);
	sem_post(philos->narrator);
}

static void	print_gluttony(t_time *print_timer, t_philo *philos)
{
	sem_wait(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(FULL_MSG, print_timer->tv_usec / 1000);
	sem_post(philos->narrator);
}

int	check_deaths(t_time *death_clock, t_time *print_timer, t_philo *philos)
{
	int		check_pulse;

	check_clock(death_clock, philos);
	check_pulse = 0;
	sem_wait(philos->grim_reaper);
	if (!*philos->death && philos->famine >= (long int) philos->to_die)
	{
		*philos->death = 1;
		print_death(print_timer, philos);
		check_pulse = 1;
	}
	else if (!*philos->death
		&& (philos->must_eat && *philos->full == philos->n_philos))
	{
		*philos->death = 1;
		print_gluttony(print_timer, philos);
		check_pulse = 1;
	}
	else if (*philos->death)
		check_pulse = 1;
	sem_post(philos->grim_reaper);
	return (check_pulse);
}

void	gluttony(t_philo *philos)
{
	if (philos->must_eat)
		philos->has_eaten += 1;
	sem_wait(philos->grim_reaper);
	if (philos->must_eat && philos->has_eaten == philos->must_eat)
		*philos->full += 1;
	sem_post(philos->grim_reaper);
}


void	print_pick_fork(t_time *print_timer, t_philo *philos)
{
	sem_wait(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(TAKEN_FORK, print_timer->tv_usec / 1000, philos->title);
	sem_post(philos->narrator);
}

void	picking_fork(t_philo *philos)
{
	sem_wait(philos->forks);
}

void	releasing_forks(t_philo *philos)
{
	sem_post(philos->forks);
	sem_post(philos->forks);
}

static int	picking_act(t_time *death_clock,
	t_time *print_timer, t_philo *philos)
{
	picking_fork(philos);
	print_pick_fork(print_timer, philos);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	picking_fork(philos);
	print_pick_fork(print_timer, philos);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	return (1);
}

static int	eating_act(t_time *death_clock,
	t_time *print_timer, t_philo *philos)
{
	philos->famine = 0;
	sem_wait(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(EAT_MSG, print_timer->tv_usec / 1000, philos->title);
	sem_post(philos->narrator);
	usleep(philos->to_eat * 1000);
	philos->famine += philos->to_eat;
	gettimeofday(death_clock, 0);
	releasing_forks(philos);
	gluttony(philos);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	return (1);
}

static int	sleeping_act(t_time *death_clock,
	t_time *print_timer, t_philo *philos)
{
	sem_wait(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(SLEEP_MSG, print_timer->tv_usec / 1000, philos->title);
	sem_post(philos->narrator);
	usleep(philos->to_sleep * 1000);
	philos->famine += philos->to_sleep;
	gettimeofday(death_clock, 0);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	return (1);
}

static int	thinking_act(t_time *death_clock,
	t_time *print_timer, t_philo *philos)
{
	sem_wait(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(THINK_MSG, print_timer->tv_usec / 1000, philos->title);
	sem_post(philos->narrator);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	return (1);
}

void	philosophers_act(t_philo *philos)
{
	t_time	death_clock;
	t_time	print_timer;

	gettimeofday(&death_clock, 0);
	philos->death_clock = death_clock.tv_usec / 1000;
	while (1)
	{
		if (!picking_act(&death_clock, &print_timer, philos))
			break ;
		if (!eating_act(&death_clock, &print_timer, philos))
			break ;
		if (!sleeping_act(&death_clock, &print_timer, philos))
			break ;
		if (!thinking_act(&death_clock, &print_timer, philos))
			break ;
	}
	exit(0);
}


static int	starting_play(t_philo *philos, int n_philos)
{
	int		i;
	int		status;
	t_pid	acts[N_OF_PHILOS];

	i = 0;
	while (i < n_philos)
	{
		acts[i] = fork();
		if (!acts[i])
			philosophers_act(&philos[i]);
		i++;
	}
	while (1)
	{
		waitpid(acts[i], &status, WNOHANG);
		if (WIFEXITED(status))
		{
			sem_wait(philos[0].grim_reaper);
			sem_wait(philos[0].narrator);
			break ;
		}
		i++;
		if (i >= n_philos)
			i = 0;
	}
	i = 0;
	while (i < n_philos)
	{
		kill(acts[i], SIGTERM);
		i++;
	}
	return (0);
}

static int	create_philos(t_sem *forks, t_sem *grim_reaper,
	t_sem *narrator, char **argv)
{
	char	death;
	int		full;
	t_philo	philos[N_OF_PHILOS];

	death = 0;
	full = 0;
	preparing_table(forks, philos, ft_atoi(argv[1]));
	preparing_scene(&full, narrator, philos, argv);
	preparing_reaper(&death, grim_reaper, philos, ft_atoi(argv[1]));
	starting_play(philos, ft_atoi(argv[1]));
	return (draw_curtains(forks, grim_reaper, narrator));
}

int	main(int argc, char *argv[])
{
	t_sem	*grim_reaper;
	t_sem	*narrator;
	t_sem	*forks;

	if (argc < 5 || argc > 6)
		return (printf(ERR_ARGS));
	if (ft_atoi(argv[1]) < 1)
		return (printf(ERR_PHILOS));
	if (ft_atoi(argv[1]) > N_OF_PHILOS)
		return (printf(ERR_N_PHILOS_1 ERR_N_PHILOS_2 ERR_N_PHILOS_3));
	if (ft_atoi(argv[2]) < 0)
		return (printf(ERR_DIE));
	if (ft_atoi(argv[3]) < 0)
		return (printf(ERR_EAT));
	if (ft_atoi(argv[4]) < 0)
		return (printf(ERR_SLEEP));
	if (argv[5] && ft_atoi(argv[5]) < 0)
		return (printf(ERR_MUST_1 ERR_MUST_2));
	forks_narrator_reaper(&forks, &narrator, &grim_reaper, ft_atoi(argv[1]));
	return (create_philos(forks, grim_reaper, narrator, argv));
}
