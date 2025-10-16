/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aertuna <aertuna@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/24 17:09:58 by aertuna           #+#    #+#             */
/*   Updated: 2024/08/31 17:06:13 by aertuna          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>

typedef struct s_philo
{
	int					philo_idx;
	pthread_mutex_t		*right_fork;
	pthread_mutex_t		*left_fork;
	pthread_t			thread;
	int					time_to_sleep;
	int					time_to_eat;
	int					time_to_die;
	int					last_meal;
	int					meal_ct;
	int					is_satisfied;
	int					must_eat;
	int					philo_nb;
	struct s_info		*info;
}	t_philo;

typedef struct s_info
{
	int					philo_nb;
	int					philo_die_t;
	int					philo_eat_t;
	int					philo_sleep_t;
	long int			start_time;
	pthread_mutex_t		*dead_lock;
	pthread_mutex_t		*forks;
	int					philo_must_eat;
	t_philo				*philo;
	int					die_flag;
}	t_info;

int				wrong_input(void);
int				input_check(int ac, char **av);
void			*philo_routine(void *philo);
long int		get_time(void);
int				initialize(t_info *info);
int				ft_atoi(const char *str);
int				ft_eat(t_philo *philo);
int				ft_sleep(t_philo *philo);
int				ft_fail_allocate(void);
int				ft_print_status(char *message, t_philo *philo);
void			ft_usleep(long int start_time);

#endif
