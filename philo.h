/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibettenc <ibettenc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 18:31:32 by ibettenc          #+#    #+#             */
/*   Updated: 2025/12/09 16:17:56 by ibettenc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <stddef.h>

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	int				left_fork;
	int				right_fork;
	long			last_meal;
	int				meals_eaten;
	pthread_t		thread;
	pthread_mutex_t	meal_mutex;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	int				n_philo;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat;
	long			start_time;
	int				stop;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print;
	pthread_mutex_t	stop_mutex;
	t_philo			*philos;
}	t_data;

/* fonctions principales */
int		parse_args(int argc, char **argv, t_data *data);
int		init_data(t_data *data);
int		start_simulation(t_data *data);
int		monitor_death(t_data *data);
int		is_philo_dead(t_data *data, int i);
void	*philo_routine(void *arg);
void	*monitor_routine(void *arg);
int		take_forks(t_philo *philo);
int		eating(t_philo *philo);
void	drop_forks(t_philo *philo);
int		sleeping(t_philo *philo);
int		thinking(t_philo *philo);

/* utils */
long	get_time_ms(void);
int		get_stop(t_data *data);
void	ft_usleep(long duration, t_data *data);
void	print_action(t_philo *philo, char *msg);
void	cleanup(t_data *data);
void	*ft_memset(void *b, int c, int len);
int		ft_atoi(char *str);
void	ft_usleep(long duration, t_data *data);
void	print_action(t_philo *philo, char *action);
int		is_one_philo(t_philo *philo);
void	print_fork(t_philo *philo);
int		lock_and_verif_stop(t_philo *philo, int fork_index);
void	choose_forks(t_philo *philo, int *first, int *second);