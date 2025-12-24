/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_play_msgs.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:45:03 by alebarbo          #+#    #+#             */
/*   Updated: 2025/12/24 01:45:45 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PLAY_MSGS_H
# define FT_PLAY_MSGS_H

# define TAKEN_FORK "%ld \x1b[1;33m%d has taken a fork\x1b[0m\n"
# define RELEASE_FORK "%ld \x1b[33m%d has released a fork\x1b[0m\n"
# define EAT_MSG "%ld \x1b[1;32m%d is eating\x1b[0m\n"
# define SLEEP_MSG "%ld \x1b[1;34m%d is sleeping\x1b[0m\n"
# define THINK_MSG "%ld \x1b[1;36m%d is thinking\x1b[0m\n"
# define DEATH_MSG "%ld \x1b[1;31m%d died\x1b[0m\n"
# define FULL_MSG "%ld \x1b[1;35mAll philosophers are full\x1b[0m\n"

#endif