/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aertuna <aertuna@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/24 17:09:39 by aertuna           #+#    #+#             */
/*   Updated: 2024/08/31 17:06:58 by aertuna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	one_philo(t_philo *philo)
{
	printf("%lu %d. has taken a fork.\n", get_time() - \
			philo->info->start_time, philo->philo_idx);
	usleep(philo->info->philo_die_t);
}

static void	more_routine(t_philo *philo)
{
	while (1)
	{
		if (!ft_eat(philo))
			break ;
		if (!ft_sleep(philo))
			break ;
	}
}

void	*philo_routine(void *philosopher)
{
	t_philo	*philo;

	philo = (t_philo *)philosopher;
	if (philo->philo_nb == 1)
		one_philo(philo);
	else
		more_routine(philo);
	return (0);
}

static void	free_all(t_info *info)
{
	int	i;

	i = 0;
	if (info->dead_lock)
	{
		pthread_mutex_destroy(info->dead_lock);
		free(info->dead_lock);
	}
	if (info->philo)
	{
		free(info->philo);
	}
	if (info->forks)
	{
		while (i < info->philo_nb)
		{
			pthread_mutex_destroy(&info->forks[i]);
			i++;
		}
		free(info->forks);
	}
	free(info);
}

int	main(int ac, char **av)
{
	t_info	*info;

	if (!input_check(ac, av))
		return (wrong_input());
	if (ft_atoi(av[1]) > 200)
	{
		printf("Too many philos");
		return (0);
	}
	info = malloc (sizeof(t_info));
	if (!info)
		return (ft_fail_allocate());
	info->philo_nb = ft_atoi(av[1]);
	info->philo_die_t = ft_atoi(av[2]);
	info->philo_eat_t = ft_atoi(av[3]);
	info->philo_sleep_t = ft_atoi(av[4]);
	info->die_flag = 0;
	if (ac == 6)
		info->philo_must_eat = ft_atoi(av[5]);
	else
		info->philo_must_eat = -1;
	initialize(info);
	free_all(info);
	return (0);
}
