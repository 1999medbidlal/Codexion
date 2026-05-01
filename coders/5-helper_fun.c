/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   5-helper_fun.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbidlal <mbidlal@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/25 16:45:27 by mbidlal           #+#    #+#             */
/*   Updated: 2026/05/01 17:18:41 by mbidlal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_codexion.h"

int	ft_sleep(long sleep_time, t_sim *sim)
{
	long	current;

	current = ft_get_time();
	while (ft_get_time() - current < sleep_time)
	{
		if (ft_read_safe(&sim->share_mutex, &sim->burned_out))
			return (1);
		else
			usleep(1000);
	}
	return (0);
}

long	ft_get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	ft_swap(t_coder **a, t_coder **b)
{
	t_coder	*tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

long	ft_read_safe(pthread_mutex_t *lock, long *value)
{
	long	arg;

	pthread_mutex_lock(lock);
	arg = *value;
	pthread_mutex_unlock(lock);
	return (arg);
}

void	ft_print_log(t_coder *c, char *output)
{
	long	sim_on;

	sim_on = ft_read_safe(&c->sim->share_mutex, &c->sim->simulation_on);
	if (!sim_on)
		return ;
	pthread_mutex_lock(&c->sim->log_mutex);
	printf("%ld %ld %s\n", ft_get_time() - c->sim->start_time, c->id, output);
	pthread_mutex_unlock(&c->sim->log_mutex);
}
