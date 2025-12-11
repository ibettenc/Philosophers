/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibettenc <ibettenc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 14:16:49 by ibettenc          #+#    #+#             */
/*   Updated: 2025/11/13 19:54:57 by ibettenc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_not_positive(int n)
{
	if (n < 0)
		return (printf("Error : positive arg only\n"), -1);
	else
		return (0);
}

static int	convert(char *str)
{
	int	n;

	n = ft_atoi(str);
	if (n == -2)
		return (printf("Error : numbers only\n"), -1);
	if (is_not_positive(n))
		return (-1);
	else
		return (n);
}

int	parse_args(int ac, char **av, t_data *data)
{
	int	i;

	i = 1;
	if (ac == 5 || ac == 6)
	{
		while (i <= ac - 1)
		{
			if (convert(av[i]) == -1)
				return (-1);
			i++;
		}
		data->n_philo = ft_atoi(av[1]);
		data->time_to_die = ft_atoi(av[2]);
		data->time_to_eat = ft_atoi(av[3]);
		data->time_to_sleep = ft_atoi(av[4]);
		if (ac == 6)
			data->must_eat = ft_atoi(av[5]);
	}
	else
		return (printf("Error : ./philo <number_of_philo> <time_to_die> "
				"<time_to_eat> <time_to_sleep> "
				"(<number_of_time_each_philo_must_eat>)\n"), -1);
	return (0);
}
