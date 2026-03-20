/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_philosophers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:19:33 by alebarbo          #+#    #+#             */
/*   Updated: 2026/03/20 14:57:18 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ft_philosophers.h>

void	check_sleep(t_time *death_clock, t_time *print_timer,
	t_philo *philos, int time)
{
	while (time)
	{
		if (time < 10)
		{
			usleep(time * 1000);
			time -= time;
			//check_clock(death_clock, philos);
			philos->famine += time;
		}
		else
		{
			usleep(10 * 1000);
			time -= 10;
			//check_clock(death_clock, philos);
			philos->famine += 10;
		}
		if (philos->famine >= (long int) philos->to_die)
		{
			check_deaths(death_clock, print_timer, philos);
			return ;
		}
	}
}

static int	draw_curtains(t_mutex *handles, t_mutex *grim_reaper, int n_philos)
{
	int			i;

	i = 0;
	while (i < n_philos)
	{
		pthread_mutex_destroy(&handles[i]);
		i++;
	}
	pthread_mutex_destroy(grim_reaper);
	return (0);
}

static int	starting_play(t_philo *philos, int n_philos)
{
	int			i;
	t_pthread	acts[N_OF_PHILOS];

	i = 0;
	while (i < n_philos)
	{
		if (i % 2 == 0)
			pthread_create(&acts[i], 0, philosophers_act, &philos[i]);
		i++;
	}
	i = 0;
	while (i < n_philos)
	{
		if (i % 2 == 1)
			pthread_create(&acts[i], 0, philosophers_act, &philos[i]);
		i++;
	}
	i = 0;
	while (i < n_philos)
	{
		pthread_join(acts[i], 0);
		i++;
	}
	return (0);
}

static int	create_philos(t_mutex *handles, t_mutex *grim_reaper,
	t_mutex *narrator, char **argv)
{
	char	forks[N_OF_PHILOS];
	char	death;
	int		full;
	t_philo	philos[N_OF_PHILOS];

	death = 0;
	full = 0;
	forks_handles_reaper(handles, grim_reaper, forks, ft_atoi(argv[1]));
	preparing_table(forks, handles, philos, ft_atoi(argv[1]));
	preparing_scene(&full, narrator, philos, argv);
	preparing_reaper(&death, grim_reaper, philos, ft_atoi(argv[1]));
	starting_play(philos, ft_atoi(argv[1]));
	return (draw_curtains(handles, grim_reaper, ft_atoi(argv[1])));
}

int	main(int argc, char *argv[])
{
	t_mutex	handles[N_OF_PHILOS];
	t_mutex	grim_reaper;
	t_mutex	narrator;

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
	return (create_philos(handles, &grim_reaper, &narrator, argv));
}
