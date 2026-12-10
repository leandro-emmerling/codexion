/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemmerli <lemmerli@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 16:12:58 by lemmerli          #+#    #+#             */
/*   Updated: 2026/12/10 18:24:21 by lemmerli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	init_sim(t_sim *sim)
{
	(void)sim;
	return (0);
}

int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(t_dongle) * sim->arguments.number_of_coders);
	if (sim->dongles == NULL)
		return (print_error("Malloc for dongles failed."));
	i = 0;
	while (i < sim->arguments.number_of_coders)
	{
		sim->dongles[i].occupied = 0;
		sim->dongles[i].available_again = 0;
		if (pthread_mutex_init(&sim->dongles[i].dongle_mutex, NULL) != 0)
			return (print_error("Mutex init went wrong."));
		if (pthread_cond_init(&sim->dongles[i].waiting_room, NULL) != 0)
			return (print_error("Waiting room init went wrong."));
		i++;
	}
	return (0);
}

static int	init_one_coder(t_sim *sim, int i)
{
	int		n;
	t_coder	*coder;

	n = sim->arguments.number_of_coders;
	coder = &sim->coders[i];
	coder->number = i;
	coder->first_dongle = &sim->dongles[i];
	if (n == 1)
		coder->second_dongle = NULL;
	else
		coder->second_dongle = &sim->dongles[(i + 1) % n];
	coder->number_of_compiles = 0;
	coder->last_compile_start = 0;
	if (pthread_mutex_init(&coder->compile_mutex, NULL) != 0)
		return (print_error("Mutex init went wrong."));
	coder->sim = sim;
	return (0);
}

int	init_coders(t_sim *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder) * sim->arguments.number_of_coders);
	if (sim->coders == NULL)
		return (print_error("Malloc for coder failed."));
	i = 0;
	while (i < sim->arguments.number_of_coders)
	{
		if (init_one_coder(sim, i) == -1)
			return (-1);
		i++;
	}
	return (0);
}
