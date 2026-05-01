/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   4-scheduler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbidlal <mbidlal@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 15:31:23 by mbidlal           #+#    #+#             */
/*   Updated: 2026/05/01 17:33:48 by mbidlal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_codexion.h"

void	get_dongle_order(t_coder *c, t_dongles **first, t_dongles **second)
{
	*first = c->right_dongle;
	*second = c->left_dongle;
	if (c->id % 2 == 0)
	{
		*first = c->left_dongle;
		*second = c->right_dongle;
	}
}

void	ft_pop_queue(t_dongles *dongle)
{
	long	i;
	long	left;
	long	right;
	long	small;

	dongle->waiting.coders[0] = dongle->waiting.coders[dongle->waiting.size
		- 1];
	dongle->waiting.size -= 1;
	i = 0;
	while ((i * 2) + 1 < dongle->waiting.size)
	{
		left = (i * 2) + 1;
		right = (i * 2) + 2;
		small = left;
		if (right < dongle->waiting.size
			&& dongle->waiting.coders[right]->request_time < \
			dongle->waiting.coders[left]->request_time)
			small = right;
		if (dongle->waiting.coders[small]->request_time < \
			dongle->waiting.coders[i]->request_time)
			ft_swap(&dongle->waiting.coders[small], &dongle->waiting.coders[i]);
		else
			break ;
		i = small;
	}
}

void	ft_add_to_queue(t_coder *c, t_dongles *dongle)
{
	long	i;
	long	first;
	long	last;

	dongle->waiting.size += 1;
	dongle->waiting.coders[dongle->waiting.size - 1] = c;
	i = dongle->waiting.size - 1;
	while (i > 0)
	{
		first = dongle->waiting.coders[(i - 1) / 2]->request_time;
		last = dongle->waiting.coders[i]->request_time;
		if (first > last)
		{
			ft_swap(&dongle->waiting.coders[i], &dongle->waiting.coders[(i - 1)
				/ 2]);
		}
		else
			break ;
		i = (i - 1) / 2;
	}
}

int	take_dongles(t_coder *c, t_dongles *d)
{
	pthread_mutex_lock(&d->lock);
	if (c->sim->params->is_edf)
	{
		c->request_time = ft_read_safe(&c->sim->share_mutex, &c->first_compile)
			+ c->sim->params->time_to_burnout;
	}
	else
		ft_change_value(&c->sim->share_mutex, &c->request_time, ft_get_time());
	ft_add_to_queue(c, d);
	while (d->waiting.coders[0] != c || !d->is_available)
	{
		if (ft_read_safe(&c->sim->share_mutex, &c->sim->burned_out))
			return (pthread_mutex_unlock(&d->lock), 1);
		pthread_cond_wait(&d->cond, &d->lock);
	}
	d->is_available = 0;
	pthread_mutex_unlock(&d->lock);
	while (ft_get_time() - ft_read_safe(&d->lock,
			&d->available_at) < c->sim->params->dongle_cooldown)
		ft_sleep(1, c->sim);
	ft_print_log(c, "has taken a dongle");
	return (0);
}

void	ft_put_dongles(t_coder *c)
{
	pthread_mutex_lock(&c->left_dongle->lock);
	ft_pop_queue(c->left_dongle);
	c->left_dongle->is_available = 1;
	c->left_dongle->available_at = ft_get_time();
	pthread_cond_broadcast(&c->left_dongle->cond);
	pthread_mutex_unlock(&c->left_dongle->lock);
	pthread_mutex_lock(&c->right_dongle->lock);
	ft_pop_queue(c->right_dongle);
	c->right_dongle->is_available = 1;
	c->right_dongle->available_at = ft_get_time();
	pthread_cond_broadcast(&c->right_dongle->cond);
	pthread_mutex_unlock(&c->right_dongle->lock);
}
