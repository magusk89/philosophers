/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_acts.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:20:51 by alebarbo          #+#    #+#             */
/*   Updated: 2025/12/28 21:48:51 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ft_philosophers.h>

static int	picking_act(t_time *death_clock,
	t_time *print_timer, t_philo *philos)
{
	philos->took_left_fork = 0;
	philos->took_right_fork = 0;
	while (!philos->took_left_fork || !philos->took_right_fork)
	{
		picking_left_fork(philos);
		print_pick_fork(print_timer, philos);
		if (check_deaths(death_clock, print_timer, philos))
			return (0);
		picking_right_fork(philos);
		print_pick_fork(print_timer, philos);
		if (check_deaths(death_clock, print_timer, philos))
			return (0);
	}
	return (1);
}

static int	eating_act(t_time *death_clock,
	t_time *print_timer, t_philo *philos)
{
	philos->famine = 0;
	pthread_mutex_lock(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(EAT_MSG, print_timer->tv_usec / 1000, philos->title);
	pthread_mutex_unlock(philos->narrator);
	usleep(philos->to_eat * 1000);
	philos->famine += philos->to_eat;
	gettimeofday(death_clock, 0);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	releasing_left_fork(philos);
	releasing_right_fork(philos);
	gluttony(philos);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	return (1);
}

static int	sleeping_act(t_time *death_clock,
	t_time *print_timer, t_philo *philos)
{
	pthread_mutex_lock(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(SLEEP_MSG, print_timer->tv_usec / 1000, philos->title);
	pthread_mutex_unlock(philos->narrator);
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
	pthread_mutex_lock(philos->narrator);
	gettimeofday(print_timer, 0);
	printf(THINK_MSG, print_timer->tv_usec / 1000, philos->title);
	pthread_mutex_unlock(philos->narrator);
	if (check_deaths(death_clock, print_timer, philos))
		return (0);
	return (1);
}

void	*philosophers_act(void *philos_actor)
{
	t_time	death_clock;
	t_time	print_timer;
	t_philo	*philos;

	philos = philos_actor;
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
	return (0);
}
