/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_move.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aertuna <aertuna@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/24 17:09:16 by aertuna           #+#    #+#             */
/*   Updated: 2024/08/31 17:06:44 by aertuna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	take_forks(t_philo *philo)
{
	if (philo->philo_idx % 2 == 0)
	{
		pthread_mutex_lock(philo->left_fork);
		if (!ft_print_status("has taken a fork", philo))
			return (pthread_mutex_unlock(philo->left_fork), 0);
		pthread_mutex_lock(philo->right_fork);
		if (!ft_print_status("has taken a fork", philo))
			return (pthread_mutex_unlock(philo->left_fork), \
					pthread_mutex_unlock(philo->right_fork), 0);
	}
	else
	{
		pthread_mutex_lock(philo->right_fork);
		if (!ft_print_status("has taken a fork", philo))
			return (pthread_mutex_unlock(philo->right_fork), 0);
		pthread_mutex_lock(philo->left_fork);
		if (!ft_print_status("has taken a fork", philo))
			return (pthread_mutex_unlock(philo->right_fork), \
					pthread_mutex_unlock(philo->left_fork), 0);
	}
	return (1);
}

static int	drop_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
	return (1);
}

int	ft_eat(t_philo *philo)
{
	if (!take_forks(philo))
		return (0);
	pthread_mutex_lock(philo->info->dead_lock);
	if (philo->meal_ct == philo->must_eat)
		philo->is_satisfied = 1;
	if (philo->info->philo_must_eat != -1)
	{
		if (philo->is_satisfied == 1)
			return (pthread_mutex_unlock(philo->left_fork), \
					pthread_mutex_unlock(philo->right_fork), \
					pthread_mutex_unlock(philo->info->dead_lock), 0);
	}
	philo->last_meal = get_time();
	pthread_mutex_unlock(philo->info->dead_lock);
	if (!ft_print_status("is eating", philo))
		return (pthread_mutex_unlock(philo->left_fork), \
				pthread_mutex_unlock(philo->right_fork), 0);
	ft_usleep(philo->time_to_eat);
	philo->meal_ct += 1;
	if (!drop_forks(philo))
		return (0);
	return (1);
}

int	ft_sleep(t_philo *philo)
{
	if (!ft_print_status("is sleeping", philo))
		return (0);
	ft_usleep(philo->time_to_sleep);
	if (!ft_print_status("is thinking", philo))
		return (0);
	return (1);
}

long int	get_time(void)
{
	struct timeval	tv;
	int				sec;
	int				usec;

	gettimeofday(&tv, NULL);
	sec = tv.tv_sec;
	usec = tv.tv_usec;
	return (sec * 1000 + usec / 1000);
}
