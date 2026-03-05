/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_err_msgs.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/24 01:45:58 by alebarbo          #+#    #+#             */
/*   Updated: 2025/12/24 01:52:47 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_ERR_MSGS_H
# define FT_ERR_MSGS_H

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

#endif