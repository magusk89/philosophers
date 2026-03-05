/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_forks.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:23:16 by alebarbo          #+#    #+#             */
/*   Updated: 2025/12/24 01:23:48 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <ft_philosophers.h>

void	picking_left_fork(t_philo *philos)
{
	pthread_mutex_lock(philos->left_handle);
	if (!*philos->left_fork)
	{
		*philos->left_fork = 1;
		philos->took_left_fork = 1;
	}
	pthread_mutex_unlock(philos->left_handle);
}

void	picking_right_fork(t_philo *philos)
{
	pthread_mutex_lock(philos->right_handle);
	if (!*philos->right_fork)
	{
		*philos->right_fork = 1;
		philos->took_right_fork = 1;
	}
	pthread_mutex_unlock(philos->right_handle);
}

void	releasing_left_fork(t_philo *philos)
{
	pthread_mutex_lock(philos->left_handle);
	*philos->left_fork = 0;
	pthread_mutex_unlock(philos->left_handle);
}

void	releasing_right_fork(t_philo *philos)
{
	pthread_mutex_lock(philos->right_handle);
	*philos->right_fork = 0;
	pthread_mutex_unlock(philos->right_handle);
}
