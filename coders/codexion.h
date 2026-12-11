/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lemmerli <lemmerli@student.42heilbronn.de> +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 13:28:02 by lemmerli          #+#    #+#             */
/*   Updated: 2026/12/11 16:08:22 by lemmerli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <string.h>
# include <pthread.h>
# include <limits.h>
# include <sys/time.h>
# include <unistd.h>
# include <stdlib.h>

typedef struct s_sim	t_sim;
typedef struct s_coder	t_coder;
typedef struct s_dongle	t_dongle;

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef struct s_args
{
	int			number_of_coders;
	int			time_to_burnout;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			number_of_compiles_required;
	int			dongle_cooldown;
	t_scheduler	scheduler;
}	t_args;

struct s_sim
{
	t_args			arguments;
	t_coder			*coders;
	t_dongle		*dongles;
	long long		start_time;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
};

struct s_coder
{
	int				number;
	pthread_t		thread;
	t_dongle		*first_dongle;
	t_dongle		*second_dongle;
	long long		last_compile_start;
	int				number_of_compiles;
	pthread_mutex_t	compile_mutex;
	t_sim			*sim;
};

struct s_dongle
{
	int				occupied;
	long long		available_again;
	pthread_mutex_t	dongle_mutex;
	pthread_cond_t	waiting_room;
	/* heap declaration later*/
};

int			print_error(char *s);
int			parsing(int argc, char **argv, t_args *args);
long long	get_time_ms(void);
void		sleep_in_steps(long long dur);
int			init_sim(t_sim *sim);
void		cleanup_sim(t_sim *sim);
int			is_stopped(t_sim *sim)

#endif