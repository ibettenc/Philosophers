/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibettenc <ibettenc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 18:31:29 by ibettenc          #+#    #+#             */
/*   Updated: 2025/12/11 16:55:53 by ibettenc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// Parse les arguments.

// Initialise la structure t_data.

// Lance la simulation (création des threads).

// Termine proprement (join threads + destroy mutexes).

#include "philo.h"

void	cleanup(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n_philo)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&data->print);
	pthread_mutex_destroy(&data->stop_mutex);
}

int	main(int ac, char **av)
{
	t_data	data;

	ft_memset(&data, 0, sizeof(t_data));
	if (parse_args(ac, av, &data) == -1)
		return (-1);
	if (init_data(&data))
		return (1);
	if (start_simulation(&data))
		return (-1);
	cleanup(&data);
	return (0);
}
/*
COMPRENDRE CE QUE FONT CES FONCTIONS :

usleep, gettimeofday, pthread_create,
pthread_detach, pthread_join, pthread_mutex_init,
pthread_mutex_destroy, pthread_mutex_lock,
pthread_mutex_unlock

//			ERREURS :		//

/!\ Test: [5 800 200 200 7]
no one should die, simulation should stop after 7 eats

/!\ Test: [4 410 200 200 10]
no one should die, simulation should stop after 10 eats

/!\ ./philo 105 800 200 200 10 | grep "eating" | wc -l
je suis sense avoir 1050

/!\ Test: [5 800 200 200] | no one should die

/!\ Test: [5 600 150 150] | no one should die

/!\ Test: [4 410 200 200] | no one should die

/!\ Test: [100 800 200 200] | no one should die
ko a retester

/!\ Test: [105 800 200 200] | no one should die

/!\ Test: [200 800 200 200] | no one should die
ko donc a retester
/!\ 

*/
