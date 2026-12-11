/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemmerli <lemmerli@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:05:30 by lemmerli          #+#    #+#             */
/*   Updated: 2026/12/11 15:21:32 by lemmerli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	cleanup_sim(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->arguments.number_of_coders;
	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&sim->dongles[i].dongle_mutex);
		pthread_cond_destroy(&sim->dongles[i].waiting_room);
		i++;
	}
	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&sim->coders[i].compile_mutex);
		i++;
	}
	free(sim->dongles);
	free(sim->coders);
	pthread_mutex_destroy(&sim->stop_mutex);
	pthread_mutex_destroy(&sim->print_mutex);
}
