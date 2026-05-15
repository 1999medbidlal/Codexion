/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2-initiation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbidlal <mbidlal@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 17:33:18 by mbidlal           #+#    #+#             */
/*   Updated: 2026/05/11 15:05:20 by mbidlal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_codexion.h"

void	*ft_free(t_sim *s, long j, int error)
{
	if (error == 1)
		fprintf(stderr, "Error: Memory allocation failed for Dongles.\n");
	else if (error == 2)
		fprintf(stderr, "Error: Memory allocation failed for Coder.\n");
	else if (error == 3)
		fprintf(stderr, "Error: Failed to create a Coder thread.\n");
	else if (error == 4)
		fprintf(stderr,
			"Error: Memory allocation failed for Dongle waiting queue.\n");
	if (s->dongles)
	{
		while (--j >= 0)
		{
			if (s->dongles[j].waiting.coders)
				free(s->dongles[j].waiting.coders);
		}
		free(s->dongles);
		s->dongles = NULL;
	}
	if (s->coders)
	{
		free(s->coders);
		s->coders = NULL;
	}
	return (NULL);
}

int	ft_free_thread(t_sim *sim, t_coder *coder, long i)
{
	long	j;

	ft_change_value(&sim->share_mutex, &sim->simulation_on, 0);
	if (sim->monitor_thread)
		pthread_join(sim->monitor_thread, NULL);
	j = 0;
	while (j < i)
	{
		if (coder[j].thread)
			pthread_join(coder[j].thread, NULL);
		j++;
	}
	ft_free(sim, sim->params->number_of_coders, 3);
	return (1);
}

t_dongles	*ft_init_dongeles(t_sim *sim, long nb)
{
	t_dongles	*dongle;
	long		i;

	dongle = malloc(nb * sizeof(t_dongles));
	if (!dongle)
		return (ft_free(sim, -1, 1));
	sim->dongles = dongle;
	i = 0;
	while (i < nb)
	{
		dongle[i].id = i + 1;
		dongle[i].available_at = 0;
		dongle[i].is_available = 1;
		pthread_mutex_init(&dongle[i].lock, NULL);
		pthread_cond_init(&dongle[i].cond, NULL);
		dongle[i].waiting.coders = malloc(nb * sizeof(t_coder *));
		if (!dongle[i].waiting.coders)
			return (ft_free(sim, i, 4));
		dongle[i].waiting.capacite = nb;
		dongle[i].waiting.size = 0;
		i++;
	}
	return (dongle);
}

t_coder	*ft_init_coder(t_sim *sim)
{
	t_coder	*coder;
	long	nb;
	long	i;

	nb = sim->params->number_of_coders;
	coder = malloc(nb * sizeof(t_coder));
	if (!coder)
		return (ft_free(sim, -1, 2));
	sim->coders = coder;
	i = 0;
	while (i < nb)
	{
		coder[i].id = i + 1;
		memset(&coder[i].thread, 0, sizeof(pthread_t));
		coder[i].right_dongle = &sim->dongles[i];
		coder[i].left_dongle = &sim->dongles[(i + 1) % nb];
		coder[i].last_comile = ft_get_time();
		coder[i].compile_count = 0;
		coder[i].request_time = 0;
		coder[i].sim = sim;
		i++;
	}
	return (coder);
}
