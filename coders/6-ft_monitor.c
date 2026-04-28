/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   6-ft_monitor.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbidlal <mbidlal@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/26 19:21:10 by mbidlal           #+#    #+#             */
/*   Updated: 2026/04/28 16:29:42 by mbidlal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_codexion.h"

void ft_change_value(pthread_mutex_t *lock, long *value, long change)
{
    pthread_mutex_lock(lock);
    *value = change;
    pthread_mutex_unlock(lock);
}
int check_burned_out(t_coder *c)
{
    long last_time;

    last_time = ft_read_safe(&c->sim->share_mutex, &c->start_compile);
    if (ft_get_time() - last_time >= c->sim->params->time_to_burnout)
        return (1);
    return (0);
}

void ft_stop_simulation(t_sim *s)
{
    long j;

    ft_change_value(&s->share_mutex, &s->simulation_on, 0);
    j = 0;
    while (j < s->params->number_of_coders)
    {
        pthread_mutex_lock(&s->dongles[j].lock);
        pthread_cond_broadcast(&s->dongles[j].cond);
        pthread_mutex_unlock(&s->dongles[j].lock);
        j++;
    }
}
int next_monitor(t_sim *s)
{
    long i;
    long coder_goal;

    i = 0;
    coder_goal = 0;
    while (i < s->params->number_of_coders)
    {
        if (check_burned_out(&s->coders[i]))
        {
            ft_change_value(&s->share_mutex, &s->burned_out, 1);
            ft_print_log(&s->coders[i], "burned out");
            return (ft_stop_simulation(s), 1);
        }
        if (ft_read_safe(&s->share_mutex,
                         &s->coders[i].compile_count) >= s->params->number_of_compiles_required)
            coder_goal += 1;
        i++;
    }
    if (coder_goal == s->params->number_of_coders)
    {
        ft_stop_simulation(s);
        return (1);
    }
    return (0);
}

void *ft_monitor(void *args)
{
    t_sim *s;

    s = (t_sim *)args;
    while (1)
    {
        if (next_monitor(s))
            break;
        usleep(1000);
    }
    return (NULL);
}
