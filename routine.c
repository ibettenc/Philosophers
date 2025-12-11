/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibettenc <ibettenc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 18:34:34 by ibettenc          #+#    #+#             */
/*   Updated: 2025/12/11 16:45:52 by ibettenc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_one_philo(t_philo *philo)
{
	if (philo->data->n_philo == 1)
	{
		pthread_mutex_lock(&philo->data->forks[philo->left_fork]);
		print_action(philo, "has taken a fork");
		pthread_mutex_unlock(&philo->data->forks[philo->left_fork]);
		ft_usleep(philo->data->time_to_die + 1, philo->data);
		pthread_mutex_lock(&philo->data->stop_mutex);
		philo->data->stop = 1;
		pthread_mutex_unlock(&philo->data->stop_mutex);
		return (1);
	}
	return (0);
}

void	print_action(t_philo *philo, char *action)
{
	long	timestamp;

	if (get_stop(philo->data))
		return ;
	pthread_mutex_lock(&philo->data->print);
	timestamp = get_time_ms() - philo->data->start_time;
	printf("%ld %d %s\n", timestamp, philo->id, action);
	pthread_mutex_unlock(&philo->data->print);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (is_one_philo(philo))
		return (NULL);
	if (philo->id % 2 == 0)
		usleep(1000);
	while (!get_stop(philo->data))
	{
		if (take_forks(philo))
			break ;
		if (!eating(philo))
		{
			drop_forks(philo);
			break ;
		}
		drop_forks(philo);
		if (!sleeping(philo))
			break ;
		if (!thinking(philo))
			break ;
	}
	return (NULL);
}

static void	*monitor_thread(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	monitor_death(data);
	return (NULL);
}

int	start_simulation(t_data *data)
{
	int			i;
	pthread_t	monitor;

	i = 0;
	data->start_time = get_time_ms();
	while (i < data->n_philo)
	{
		if (pthread_create(&data->philos[i].thread, NULL,
				philo_routine, &data->philos[i]) != 0)
			return (printf("Error: philo thread failed\n"), -1);
		i++;
	}
	pthread_create(&monitor, NULL, monitor_thread, data);
	i = 0;
	while (i < data->n_philo)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
	pthread_join(monitor, NULL);
	return (0);
}
