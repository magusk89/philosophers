/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 20:02:45 by alebarbo          #+#    #+#             */
/*   Updated: 2025/12/24 02:36:38 by alebarbo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static void	check_whitespace(const char *nptr, int *i, int *sign)
{
	while (nptr[*i] == '+' || nptr[*i] == '-'
		|| nptr[*i] == ' ' || (nptr[*i] >= '\t' && nptr[*i] <= '\r'))
	{
		if (nptr[*i] == '+')
		{
			*i += 1;
			break ;
		}
		if (nptr[*i] == '-')
		{
			*sign = -1;
			*i += 1;
			break ;
		}
		*i += 1;
	}
}

/******************************************************************
* @file ft_atoi.c
*
* Converts the initial portion of the string pointed to by \em nptr
* to int.
*
* @param nptr: string from which the integer will be extracted.
*
* @return Returns the converted value or 0 on error.
******************************************************************/

int	ft_atoi(const char *nptr)
{
	int		res;
	int		sign;
	int		i;

	res = 0;
	sign = 1;
	i = 0;
	check_whitespace(nptr, &i, &sign);
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		res = (res * 10) + (nptr[i] - '0');
		i++;
	}
	return (res * sign);
}
