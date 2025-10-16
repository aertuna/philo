/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_check.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aertuna <aertuna@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/24 17:08:51 by aertuna           #+#    #+#             */
/*   Updated: 2024/08/27 17:22:55 by aertuna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	only_nb(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

static int	bigger_then_zero(int nb)
{
	if (nb > 0)
		return (1);
	return (0);
}

static int	meal_check(int nb)
{
	if (nb >= 0)
		return (1);
	return (0);
}

static int	input_check_six(int ac, char **av)
{
	int	i;

	i = 1;
	if (ac == 6)
	{
		if (only_nb(av[1]) && only_nb(av[2]) && \
			only_nb(av[3]) && only_nb(av[4]) && only_nb(av[5]))
		{
			while (i >= 4)
			{
				if (bigger_then_zero(ft_atoi(av[i]) != 1))
					return (0);
				i++;
			}
			if (meal_check(ft_atoi(av[5])) != 1)
				return (0);
			return (1);
		}
	}
	return (0);
}

int	input_check(int ac, char **av)
{
	int	i;

	i = 1;
	if (ac == 5)
	{
		if (only_nb(av[1]) && only_nb(av[2]) && \
			only_nb(av[3]) && only_nb(av[4]))
		{
			while (i >= 4)
			{
				if (bigger_then_zero(ft_atoi(av[i]) != 1))
					return (0);
				i++;
			}
			return (1);
		}
	}
	else if (ac == 6)
	{
		if (input_check_six(ac, av))
			return (1);
	}
	return (0);
}
