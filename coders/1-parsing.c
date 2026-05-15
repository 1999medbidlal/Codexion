/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   1-parsing.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbidlal <mbidlal@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 15:08:58 by mbidlal           #+#    #+#             */
/*   Updated: 2026/05/10 00:56:03 by mbidlal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_codexion.h"

static long	ft_atoi(char *str)
{
	int		i;
	long	number;

	i = 0;
	number = 0;
	while ((str[i] > 9 && str[i] < 13) || str[i] == ' ')
		i++;
	if (str[i] == '-' || str[i] == '\0')
		return (-1);
	if (str[i] == '+')
		i++;
	while (str[i] >= '0' && str[i] <= '9')
	{
		number = number * 10 + (str[i] - '0');
		if (number > 2147483647)
			return (-1);
		i++;
	}
	if (str[i] != '\0')
		return (-1);
	return (number);
}

static int	ft_check_args(char **arr)
{
	if (ft_atoi(arr[1]) == 0)
	{
		fprintf(stderr, "Error: number_of_coders must be > 0\n");
		return (1);
	}
	if (ft_atoi(arr[2]) == 0)
	{
		fprintf(stderr, "Error: time to burnout must be > 0\n");
		return (1);
	}
	if (ft_atoi(arr[6]) == 0)
	{
		fprintf(stderr, "Error: number_of_compile must be > 0\n");
		return (1);
	}
	return (0);
}

static int	ft_init_params(char **arr, t_params *params)
{
	if (ft_check_args(arr))
		return (1);
	params->number_of_coders = ft_atoi(arr[1]);
	params->time_to_burnout = ft_atoi(arr[2]);
	params->time_to_compile = ft_atoi(arr[3]);
	params->time_to_debug = ft_atoi(arr[4]);
	params->time_to_refactor = ft_atoi(arr[5]);
	params->nb_compile_r = ft_atoi(arr[6]);
	params->dongle_cooldown = ft_atoi(arr[7]);
	if (strcmp(arr[8], "edf") == 0)
		params->is_edf = 1;
	else
		params->is_edf = 0;
	return (0);
}

int	valid_parameter(int ac, char **av, t_params *p)
{
	long	i;

	i = 1;
	while (i < ac - 1)
	{
		if (ft_atoi(av[i]) == -1)
		{
			fprintf(stderr, "Error: Please enter in argument"
				" %ld a positive integer.\n", i + 1);
			return (1);
		}
		i++;
	}
	if (strcmp(av[ac - 1], "fifo") && strcmp(av[ac - 1], "edf"))
	{
		fprintf(stderr, "Error: scheduler must be 'fifo' or 'edf'.\n");
		return (1);
	}
	else
		return (ft_init_params(av, p));
	return (0);
}
