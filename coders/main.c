/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemmerli <lemmerli@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 13:27:55 by lemmerli          #+#    #+#             */
/*   Updated: 2026/12/11 15:22:36 by lemmerli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim	sim;

	if (parsing(argc, argv, &sim.arguments) == -1)
		return (1);
	if (init_sim(&sim) == -1)
		return (1);
	cleanup_sim(&sim);
	return (0);
}
