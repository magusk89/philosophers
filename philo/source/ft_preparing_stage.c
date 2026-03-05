/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_preparing_stage.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:28:58 by alebarbo          #+#    #+#             */
/*   Updated: 2025/12/26 16:10:40 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ft_philosophers.h>

void	forks_handles_reaper(t_mutex *handles, t_mutex *grim_reaper,
	char *forks, int n_philos)
{
	int		i;

	i = 0;
	while (i < n_philos)
	{
		forks[i] = 0;
		pthread_mutex_init(&handles[i], 0);
		i++;
	}
	pthread_mutex_init(grim_reaper, 0);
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
		philos[i].took_left_fork = 0;
		philos[i].took_right_fork = 0;
		philos[i].title = i + 1;
		philos[i].n_philos = n_philos;
		i++;
	}
}

void	preparing_scene(int *full, t_mutex *narrator,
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

void	preparing_reaper(char *death, t_mutex *grim_reaper,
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
