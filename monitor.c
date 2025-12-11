/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibettenc <ibettenc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 18:34:32 by ibettenc          #+#    #+#             */
/*   Updated: 2025/12/11 15:56:14 by ibettenc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_philo_dead(t_data *data, int i)
{
	long	now;
	long	last_meal;

	pthread_mutex_lock(&data->philos[i].meal_mutex);
	last_meal = data->philos[i].last_meal;
	pthread_mutex_unlock(&data->philos[i].meal_mutex);
	now = get_time_ms();
	if (now - last_meal > data->time_to_die)
	{
		pthread_mutex_lock(&data->print);
		printf("%ld %d died\n", now - data->start_time, data->philos[i].id);
		pthread_mutex_unlock(&data->print);
		pthread_mutex_lock(&data->stop_mutex);
		data->stop = 1;
		pthread_mutex_unlock(&data->stop_mutex);
		return (-1);
	}
	return (0);
}

static int	all_ate_enough(t_data *data)
{
	int	i;
	int	ate;

	i = 0;
	while (i < data->n_philo)
	{
		pthread_mutex_lock(&data->philos[i].meal_mutex);
		ate = data->philos[i].meals_eaten;
		pthread_mutex_unlock(&data->philos[i].meal_mutex);
		if (ate < data->must_eat)
			return (0);
		i++;
	}
	pthread_mutex_lock(&data->stop_mutex);
	data->stop = 1;
	pthread_mutex_unlock(&data->stop_mutex);
	return (1);
}

int	monitor_death(t_data *data)
{
	int	i;

	while (!get_stop(data))
	{
		i = 0;
		while (i < data->n_philo)
		{
			if (is_philo_dead(data, i) == -1)
				return (-1);
			i++;
		}
		if (data->must_eat > 0 && all_ate_enough(data))
			return (0);
		usleep(1000);
	}
	return (0);
}
