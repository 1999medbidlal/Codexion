/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbidlal <mbidlal@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 17:30:31 by mbidlal           #+#    #+#             */
/*   Updated: 2026/05/01 17:16:43 by mbidlal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_codexion.h"

void	ft_destroy(t_sim *s)
{
	long	i;

	pthread_mutex_destroy(&s->share_mutex);
	pthread_mutex_destroy(&s->log_mutex);
	i = 0;
	while (i < s->params->number_of_coders)
	{
		pthread_mutex_destroy(&s->dongles[i].lock);
		pthread_cond_destroy(&s->dongles[i].cond);
		i++;
	}
}

int	main(int ac, char **av)
{
	t_params	params;
	t_sim		sim;
	int			rtn;

	memset(&sim, 0, sizeof(t_sim));
	sim.params = &params;
	pthread_mutex_init(&sim.share_mutex, NULL);
	pthread_mutex_init(&sim.log_mutex, NULL);
	if (ac != 9)
	{
		fprintf(stderr, "Error: You must enter exactly 8 arguments.\n");
		return (1);
	}
	if (valid_parameter(ac, av, sim.params))
		return (1);
	rtn = ft_simulation(&sim);
	ft_free(&sim, params.number_of_coders, 0);
	return (rtn);
}
