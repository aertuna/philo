/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aertuna <aertuna@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/24 17:08:22 by aertuna           #+#    #+#             */
/*   Updated: 2024/08/31 17:06:28 by aertuna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	prepare_philos(t_info *info)
{
	int	i;

	i = 0;
	while (i < info->philo_nb)
	{
		info->philo[i].philo_idx = i + 1;
		info->philo[i].meal_ct = 0;
		info->philo[i].time_to_eat = info->philo_eat_t;
		info->philo[i].time_to_sleep = info->philo_sleep_t;
		info->philo[i].time_to_die = info->philo_die_t;
		info->philo[i].philo_nb = info->philo_nb;
		info->philo[i].left_fork = &info->forks[i];
		info->philo[i].last_meal = get_time();
		info->philo[i].is_satisfied = 0;
		if (info->philo_must_eat != -1)
			info->philo[i].must_eat = info->philo_must_eat;
		else
			info->philo[i].must_eat = -1;
		if (i + 1 == info->philo_nb)
			info->philo[i].right_fork = &info->forks[0];
		else
			info->philo[i].right_fork = &info->forks[i + 1];
		info->philo[i].info = info;
		i++;
	}
}

static int	be_ready_locks(t_info *info)
{
	int	i;

	i = 0;
	info->philo = malloc (info->philo_nb * sizeof(t_philo));
	if (!info->philo)
		return (ft_fail_allocate());
	info->forks = malloc (sizeof(pthread_mutex_t) * info->philo_nb);
	if (! info->forks)
		return (ft_fail_allocate());
	info->dead_lock = malloc (sizeof(pthread_mutex_t));
	if (!info->dead_lock)
		return (ft_fail_allocate());
	pthread_mutex_init(info->dead_lock, NULL);
	while (i < info->philo_nb)
	{
		pthread_mutex_init(&info->forks[i], NULL);
		i++;
	}
	return (1);
}

static int	check_satisfied(t_info *info)
{
	int	i;

	i = 0;
	pthread_mutex_lock(info->dead_lock);
	while (i < info->philo_nb)
	{
		if (info->philo[i].is_satisfied == 0)
		{
			pthread_mutex_unlock(info->dead_lock);
			return (0);
		}
		i++;
	}
	pthread_mutex_unlock(info->dead_lock);
	return (1);
}

static int	check_dead(t_info *info)
{
	int	i;

	pthread_mutex_lock(info->dead_lock);
	i = 0;
	while (i < info->philo_nb)
	{
		if (!info->philo[i].is_satisfied && \
			get_time() - info->philo[i].last_meal > info->philo_die_t)
		{
			info->die_flag = 1;
			printf("%lu %d died.\n", get_time() - \
					info->start_time, info->philo[i].philo_idx);
			return (pthread_mutex_unlock(info->dead_lock), 1);
		}
		i++;
	}
	pthread_mutex_unlock(info->dead_lock);
	return (0);
}

int	initialize(t_info *info)
{
	int	i;

	i = 0;
	info->start_time = get_time();
	if (!be_ready_locks(info))
		return (0);
	prepare_philos(info);
	while (i < info->philo_nb)
	{
		pthread_create(&info->philo[i].thread, NULL, \
		philo_routine, &info->philo[i]);
		i++;
	}
	i = 0;
	while (1)
	{
		if (check_dead(info) || check_satisfied(info))
			break ;
	}
	while (i < info->philo_nb)
	{
		pthread_join(info->philo[i].thread, NULL);
		i++;
	}
	return (0);
}
