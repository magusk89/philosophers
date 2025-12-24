/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_forks.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:24:30 by alebarbo          #+#    #+#             */
/*   Updated: 2025/12/24 01:35:32 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ft_philosophers.h>

void	print_pick_fork(t_time *print_timer, t_philo *philos)
{
	if (philos->took_left_fork == 1)
	{
		philos->took_left_fork = 2;
		gettimeofday(print_timer, 0);
		printf(TAKEN_FORK, print_timer->tv_usec / 1000, philos->title);
	}
	if (philos->took_right_fork == 1)
	{
		philos->took_right_fork = 2;
		gettimeofday(print_timer, 0);
		printf(TAKEN_FORK, print_timer->tv_usec / 1000, philos->title);
	}
}

void	print_release_fork(t_time *print_timer, t_philo *philos)
{
	gettimeofday(print_timer, 0);
	printf(RELEASE_FORK, print_timer->tv_usec / 1000, philos->title);
}
