/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibettenc <ibettenc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 18:34:29 by ibettenc          #+#    #+#             */
/*   Updated: 2025/12/02 17:29:19 by ibettenc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// Allocation mémoire (malloc).

// Initialisation des mutex (forks + print).

// Création des threads (pthread_create).

// Lancement de la routine pour chaque philosophe.

#include "philo.h"

static int	init_mutex(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n_philo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (printf("Error : Mutex failed\n"), -1);
		i++;
	}
	if (pthread_mutex_init(&data->print, NULL) != 0)
		return (printf("Error : Mutex failed\n"), -1);
	if (pthread_mutex_init(&data->stop_mutex, NULL) != 0)
		return (printf("Error : mutex failed\n"), -1);
	return (0);
}

static int	init_philo(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n_philo)
	{
		data->philos[i].id = i;
		data->philos[i].left_fork = i;
		data->philos[i].right_fork = (i + 1) % data->n_philo;
		data->philos[i].last_meal = data->start_time;
		data->philos[i].meals_eaten = 0;
		data->philos[i].data = data;
		pthread_mutex_init(&data->philos[i].meal_mutex, NULL);
		i++;
	}
	return (0);
}

int	init_data(t_data *data)
{
	data->stop = 0;
	data->philos = malloc(sizeof(t_philo) * data->n_philo);
	if (!data->philos)
		return (printf("Error : Malloc failed\n"), -1);
	data->forks = malloc(sizeof(pthread_mutex_t) * data->n_philo);
	if (!data->forks)
	{
		free(data->philos);
		return (printf("Error : Malloc failed\n"), -1);
	}
	if (init_mutex(data) == -1)
		return (-1);
	data->start_time = get_time_ms();
	if (init_philo(data) == -1)
		return (-1);
	return (0);
}
