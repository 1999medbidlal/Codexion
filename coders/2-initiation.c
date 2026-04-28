/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   2-initiation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbidlal <mbidlal@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 17:33:18 by mbidlal           #+#    #+#             */
/*   Updated: 2026/04/28 16:28:13 by mbidlal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_codexion.h"

void *ft_free(t_sim *s, long j, int e)
{
    if (e)
        fprintf(stderr, "Error: Allocation error.\n");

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
    return NULL;
}

int ft_free_thread(t_sim *sim, t_coder *coder, long i)
{
    long j;

    sim->simulation_on = 0;
    j = 0;
    while (j < i)
        pthread_join(coder[j++].thread, NULL);
    ft_free(sim, sim->params->number_of_coders, 1);
    return (1);
}

t_dongles *ft_init_dongeles(t_sim *sim, long nb)
{
    t_dongles *dongle;
    long i;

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
            return (ft_free(sim, i, 1));
        dongle[i].waiting.capacite = nb;
        dongle[i].waiting.size = 0;
        i++;
    }
    return dongle;
}

t_coder *ft_init_coder(t_sim *sim)
{
    t_coder *coder;
    long nb;
    long i;

    nb = sim->params->number_of_coders;
    coder = malloc(nb * sizeof(t_coder));
    if (!coder)
        return (ft_free(sim, -1, 1));
    sim->coders = coder;
    i = 0;
    while (i < nb)
    {
        coder[i].id = i + 1;
        memset(&coder[i].thread, 0, sizeof(pthread_t));
        coder[i].left_dongle = &sim->dongles[i];
        coder[i].right_dongle = &sim->dongles[(i + 1) % nb];
        coder[i].start_compile = ft_get_time();
        coder[i].compile_count = 0;
        coder[i].request_time = 0;
        coder[i].sim = sim;
        i++;
    }
    return (coder);
}
