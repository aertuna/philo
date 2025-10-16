/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aertuna <aertuna@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/24 17:10:15 by aertuna           #+#    #+#             */
/*   Updated: 2024/08/31 17:07:12 by aertuna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi(const char *str)
{
	int			i;
	int			sign;
	long int	nb;

	sign = 1;
	i = 0;
	nb = 0;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		nb = (nb * 10) + str[i++] - 48;
		if (nb > 2147483648 && sign == -1)
			return (0);
		if (nb > 2147483647 && sign == 1)
			return (-1);
	}
	return ((int)nb * sign);
}

int	ft_print_status(char *message, t_philo *philo)
{
	pthread_mutex_lock(philo->info->dead_lock);
	if (philo->info->die_flag == 0)
	{
		printf("%lu %d %s.\n", get_time() - \
				philo->info->start_time, philo->philo_idx, message);
		pthread_mutex_unlock(philo->info->dead_lock);
		return (1);
	}
	pthread_mutex_unlock(philo->info->dead_lock);
	return (0);
}

void	ft_usleep(long int time)
{
	long int	start_time;

	start_time = get_time();
	while (get_time() < start_time + time)
		usleep(100);
}

int	ft_fail_allocate(void)
{
	printf("Failed to allocate.\n");
	return (0);
}

int	wrong_input(void)
{
	printf("Wrong input!");
	return (0);
}
