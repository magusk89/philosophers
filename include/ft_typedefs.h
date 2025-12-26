/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_typedefs.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:39:46 by alebarbo          #+#    #+#             */
/*   Updated: 2025/12/26 16:10:21 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_TYPEDEFS_H
# define FT_TYPEDEFS_H

# include <pthread.h>
# include <sys/time.h>

typedef struct timeval	t_time;
typedef pthread_t		t_pthread;
typedef pthread_mutex_t	t_mutex;
typedef struct s_philo
{
	char				*left_fork;
	char				*right_fork;
	t_mutex				*left_handle;
	t_mutex				*right_handle;
	char				took_left_fork;
	char				took_right_fork;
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
	t_mutex				*narrator;
}						t_philo;

#endif