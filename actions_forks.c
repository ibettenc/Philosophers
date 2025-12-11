/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_forks.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibettenc <ibettenc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 18:19:13 by ibettenc          #+#    #+#             */
/*   Updated: 2025/12/09 16:19:26 by ibettenc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	choose_forks(t_philo *philo, int *first, int *second)
{
	if (philo->id % 2 == 0)
	{
		*first = philo->left_fork;
		*second = philo->right_fork;
	}
	else
	{
		*first = philo->right_fork;
		*second = philo->left_fork;
	}
}

int	lock_and_verif_stop(t_philo *philo, int fork_index)
{
	pthread_mutex_lock(&philo->data->forks[fork_index]);
	if (get_stop(philo->data))
	{
		pthread_mutex_unlock(&philo->data->forks[fork_index]);
		return (1);
	}
	return (0);
}

void	drop_forks(t_philo *philo)
{
	pthread_mutex_unlock(&philo->data->forks[philo->left_fork]);
	pthread_mutex_unlock(&philo->data->forks[philo->right_fork]);
}

int	lock_fork(t_philo *philo, int fork)
{
	pthread_mutex_lock(&philo->data->forks[fork]);
	if (get_stop(philo->data))
	{
		pthread_mutex_unlock(&philo->data->forks[fork]);
		return (1);
	}
	return (0);
}

void	print_fork(t_philo *philo)
{
	long	time;

	time = get_time_ms() - philo->data->start_time;
	pthread_mutex_lock(&philo->data->print);
	printf("%ld %d has taken a fork\n", time, philo->id);
	pthread_mutex_unlock(&philo->data->print);
}
