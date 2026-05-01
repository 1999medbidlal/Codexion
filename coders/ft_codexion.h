/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_codexion.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbidlal <mbidlal@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 17:20:58 by mbidlal           #+#    #+#             */
/*   Updated: 2026/05/01 17:31:34 by mbidlal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_CODEXION_H
# define FT_CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_sim		t_sim;
typedef struct s_dongles	t_dongles;

//---------- struct coder ----------
typedef struct s_coder
{
	long					id;
	pthread_t				thread;
	t_dongles				*left_dongle;
	t_dongles				*right_dongle;
	long					first_compile;
	long					compile_count;
	long					request_time;
	t_sim					*sim;
}							t_coder;

//----------- struct queue ---------
typedef struct s_queue
{
	t_coder					**coders;
	long					size;
	long					capacite;
}							t_queue;

//--------- struct dongles ---------
typedef struct s_dongles
{
	long					id;
	long					available_at;
	int						is_available;
	t_queue					waiting;
	pthread_mutex_t			lock;
	pthread_cond_t			cond;
}							t_dongles;

//----------struct params ----------
typedef struct s_params
{
	long					number_of_coders;
	long					time_to_burnout;
	long					time_to_compile;
	long					time_to_debug;
	long					time_to_refactor;
	long					nb_compile_r;
	long					dongle_cooldown;
	int						is_edf;
}							t_params;

//--------- struct sim ------------
typedef struct s_sim
{
	t_params				*params;
	t_dongles				*dongles;
	t_coder					*coders;
	pthread_t				monitor_thread;
	pthread_mutex_t			share_mutex;
	pthread_mutex_t			log_mutex;
	int						start_flag;
	long					start_time;
	long					burned_out;
	long					simulation_on;
}							t_sim;

//------------- 1 - parcing -------------------
long						ft_atoi(char *str);
int							ft_init_params(char **arr, t_params *params);
int							valid_parameter(int ac, char **av, t_params *p);

//------------- 2 - initiation ---------------
int							ft_free_thread(t_sim *sim, t_coder *coder, long i);
void						*ft_free(t_sim *s, long j, int e);
t_dongles					*ft_init_dongeles(t_sim *sim, long nb);
t_coder						*ft_init_coder(t_sim *sim);

//------------ 3-simulation ---------------
int							ft_simulation(t_sim *sim);

//------------ 4-scheduler -----------------
void						get_dongle_order(t_coder *c, t_dongles **first,
								t_dongles **second);
int							take_dongles(t_coder *c, t_dongles *d);
void						ft_put_dongles(t_coder *c);

//----------- 5-helper_fun ----------------
int							ft_sleep(long sleep_time, t_sim *sim);
long						ft_get_time(void);
void						ft_swap(t_coder **a, t_coder **b);
long						ft_read_safe(pthread_mutex_t *lock, long *value);
void						ft_print_log(t_coder *c, char *output);

//----------- 6-monitor -------------
void						ft_change_value(pthread_mutex_t *lock, long *value,
								long change);
void						*ft_monitor(void *args);
//---------- codexion ---------------
void						ft_destroy(t_sim *s);
#endif
