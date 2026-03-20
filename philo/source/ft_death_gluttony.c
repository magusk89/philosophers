/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_death_gluttony.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:26:22 by alebarbo          #+#    #+#             */
/*   Updated: 2026/03/20 22:43:35 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ft_philosophers.h>

void	check_clock(t_time *death_clock, t_philo *philos)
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
	pthread_mutex_lock(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(DEATH_MSG, print_timer->tv_usec / 1000, philos->title);
	pthread_mutex_unlock(philos->narrator);
}

static void	print_gluttony(t_time *print_timer, t_philo *philos)
{
	pthread_mutex_lock(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(FULL_MSG, print_timer->tv_usec / 1000);
	pthread_mutex_unlock(philos->narrator);
}

int	check_deaths(t_time *death_clock, t_time *print_timer, t_philo *philos)
{
	check_clock(death_clock, philos);
	pthread_mutex_lock(philos->grim_reaper);
	if (*philos->death)
	{
		pthread_mutex_unlock(philos->grim_reaper);
		return (1);
	}
	else if (philos->famine >= (long int) philos->to_die)
	{
		*philos->death = 1;
		print_death(print_timer, philos);
		pthread_mutex_unlock(philos->grim_reaper);
		return (1);
	}
	else if (philos->must_eat && *philos->full == philos->n_philos)
	{
		*philos->death = 1;
		print_gluttony(print_timer, philos);
		pthread_mutex_unlock(philos->grim_reaper);
		return (1);
	}
	pthread_mutex_unlock(philos->grim_reaper);
	return (0);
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
