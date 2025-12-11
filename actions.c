/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibettenc <ibettenc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 18:05:44 by ibettenc          #+#    #+#             */
/*   Updated: 2025/12/11 15:56:27 by ibettenc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	take_forks(t_philo *philo)
{
	int	first;
	int	second;

	choose_forks(philo, &first, &second);
	if (lock_and_verif_stop(philo, first))
		return (1);
	print_fork(philo);
	if (lock_and_verif_stop(philo, second))
	{
		pthread_mutex_unlock(&philo->data->forks[first]);
		return (1);
	}
	print_fork(philo);
	return (0);
}

int	eating(t_philo *philo)
{
	long	start;

	if (get_stop(philo->data))
		return (0);
	pthread_mutex_lock(&philo->data->print);
	if (!get_stop(philo->data))
	{
		printf("%ld %d is eating\n", get_time_ms()
			- philo->data->start_time, philo->id);
	}
	pthread_mutex_unlock(&philo->data->print);
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal = get_time_ms();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_mutex);
	start = get_time_ms();
	while (!get_stop(philo->data)
		&& get_time_ms() - start < philo->data->time_to_eat)
		ft_usleep(200, philo->data);
	return (!get_stop(philo->data));
}

int	sleeping(t_philo *philo)
{
	if (get_stop(philo->data))
		return (0);
	pthread_mutex_lock(&philo->data->print);
	if (!get_stop(philo->data))
	{
		printf("%ld %d is sleeping\n", get_time_ms()
			- philo->data->start_time, philo->id);
	}
	pthread_mutex_unlock(&philo->data->print);
	ft_usleep(philo->data->time_to_sleep, philo->data);
	return (!get_stop(philo->data));
}

int	thinking(t_philo *philo)
{
	if (get_stop(philo->data))
		return (0);
	pthread_mutex_lock(&philo->data->print);
	if (!get_stop(philo->data))
	{
		printf("%ld %d is thinking\n", get_time_ms()
			- philo->data->start_time, philo->id);
	}
	pthread_mutex_unlock(&philo->data->print);
	return (!get_stop(philo->data));
}
