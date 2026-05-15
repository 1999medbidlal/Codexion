/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   4-scheduler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbidlal <mbidlal@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 15:31:23 by mbidlal           #+#    #+#             */
/*   Updated: 2026/05/10 01:57:27 by mbidlal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_codexion.h"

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
	long	child;
	long	parent;

	dongle->waiting.size += 1;
	dongle->waiting.coders[dongle->waiting.size - 1] = c;
	i = dongle->waiting.size - 1;
	while (i > 0)
	{
		parent = dongle->waiting.coders[(i - 1) / 2]->request_time;
		child = dongle->waiting.coders[i]->request_time;
		if (parent > child)
		{
			ft_swap(&dongle->waiting.coders[i], &dongle->waiting.coders[(i - 1)
				/ 2]);
		}
		else
			break ;
		i = (i - 1) / 2;
	}
}

long	choice_scheduler(t_coder *c)
{
	if (c->sim->params->is_edf)
	{
		ft_change_value(&c->sim->share_mutex, &c->request_time,
			ft_read_safe(&c->sim->share_mutex, &c->last_comile)
			+ c->sim->params->time_to_burnout);
		return (c->request_time);
	}
	else
	{
		ft_change_value(&c->sim->share_mutex, &c->request_time, ft_get_time());
		return (c->request_time);
	}
}

int	take_dongles(t_coder *c, t_dongles *d)
{
	choice_scheduler(c);
	pthread_mutex_lock(&d->lock);
	ft_add_to_queue(c, d);
	while (d->waiting.coders[0] != c || !d->is_available
		|| ft_get_time() < d->available_at)
	{
		if (ft_read_safe(&c->sim->share_mutex, &c->sim->burned_out))
			return (pthread_mutex_unlock(&d->lock), 1);
		if (d->waiting.coders[0] == c && d->is_available
			&& ft_get_time() < d->available_at)
		{
			pthread_mutex_unlock(&d->lock);
			if (ft_sleep(d->available_at - ft_get_time(), c->sim))
				return (1);
			pthread_mutex_lock(&d->lock);
		}
		else
			pthread_cond_wait(&d->cond, &d->lock);
	}
	d->is_available = 0;
	ft_pop_queue(d);
	pthread_mutex_unlock(&d->lock);
	ft_print_log(c, "has taken a dongle");
	return (0);
}

void	ft_put_dongles(t_coder *c)
{
	pthread_mutex_lock(&c->left_dongle->lock);
	c->left_dongle->is_available = 1;
	c->left_dongle->available_at = ft_get_time()
		+ c->sim->params->dongle_cooldown;
	pthread_cond_broadcast(&c->left_dongle->cond);
	pthread_mutex_unlock(&c->left_dongle->lock);
	pthread_mutex_lock(&c->right_dongle->lock);
	c->right_dongle->is_available = 1;
	c->right_dongle->available_at = ft_get_time()
		+ c->sim->params->dongle_cooldown;
	pthread_cond_broadcast(&c->right_dongle->cond);
	pthread_mutex_unlock(&c->right_dongle->lock);
}
