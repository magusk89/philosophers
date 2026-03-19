/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_philosophers.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:51:08 by alebarbo          #+#    #+#             */
/*   Updated: 2026/03/19 01:00:21 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PHILOSOPHERS_H
# define FT_PHILOSOPHERS_H
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <ft_typedefs.h>
# include <ft_err_msgs.h>
# include <ft_play_msgs.h>

int		ft_atoi(const char *nptr);
void	forks_handles_reaper(t_mutex *handles, t_mutex *grim_reaper,
			char *forks, int n_philos);
void	preparing_table(char *forks, t_mutex *handles,
			t_philo *philos, int n_philos);
void	preparing_scene(int *full, t_mutex *narrator,
			t_philo *philos, char **argv);
void	preparing_reaper(char *death, t_mutex *grim_reaper,
			t_philo *philos, int n_philos);
void	gluttony(t_philo *philos);
void	check_clock(t_time *death_clock, t_philo *philos);
int		check_deaths(t_time *death_clock,
			t_time *print_timer, t_philo *philos);
void	check_sleep(t_time *death_clock, t_time *print_timer,
			t_philo *philos, int time);
void	print_pick_fork(t_time *print_timer, t_philo *philos);
void	print_release_fork(t_time *print_timer, t_philo *philos);
void	picking_left_fork(t_philo *philos);
void	picking_right_fork(t_philo *philos);
void	releasing_left_fork(t_philo *philos);
void	releasing_right_fork(t_philo *philos);
void	*philosophers_act(void *philos_actor);

#endif