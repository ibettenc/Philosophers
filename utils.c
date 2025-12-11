/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibettenc <ibettenc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 18:34:26 by ibettenc          #+#    #+#             */
/*   Updated: 2025/12/11 16:44:58 by ibettenc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// ft_atoi() ou ft_atol() (convertir les arguments)

// Vérifications de validité des arguments

// Libération mémoire (cleanup())

// Initialisations par défaut, etc.

#include "philo.h"

int	ft_atoi(char *str)
{
	unsigned int	n;
	int				i;
	int				sign;

	i = 0;
	n = 0;
	sign = 1;
	while (str[i] == ' ' || str[i] == 127 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = sign * -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		n = (n * 10) + (str[i] - '0');
		i++;
	}
	if (str[i] != '\0')
		return (-2);
	return (sign * (int)n);
}

void	*ft_memset(void *b, int c, int len)
{
	unsigned char	*pif;

	pif = (unsigned char *) b;
	while (len > 0)
	{
		*pif = (unsigned char) c;
		pif++;
		len--;
	}
	return (b);
}

long	get_time_ms(void)
{
	struct timeval	tv;
	long			ms;

	gettimeofday(&tv, NULL);
	ms = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
	return (ms);
}

void	ft_usleep(long duration, t_data *data)
{
	long	start;

	start = get_time_ms();
	while (!get_stop(data))
	{
		if (get_time_ms() - start >= duration)
			break ;
		usleep(200);
	}
}

int	get_stop(t_data *data)
{
	int	stop;

	pthread_mutex_lock(&data->stop_mutex);
	stop = data->stop;
	pthread_mutex_unlock(&data->stop_mutex);
	return (stop);
}
