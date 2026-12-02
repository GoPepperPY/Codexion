/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gopiment <gopiment@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 19:47:31 by gopiment          #+#    #+#             */
/*   Updated: 2026/12/02 14:43:32 by gopiment         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include "pthread.h"
# include "stdio.h"
# include "stdlib.h"
# include "string.h"
# include "unistd.h"
# include "sys/time.h"
# include "bits/pthreadtypes.h"
# include "unistd.h"

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef struct s_request
{
	int		coder_id;
	long	seq;
	long	deadline;
}	t_request;

typedef struct s_heap
{
	t_request	*data;
	int			size;
	int			capacity;
	t_scheduler	scheduler;
}	t_heap;

typedef struct s_codex
{
	int			coders;
	long		time_to_bo;
	long		time_to_compile;
	long		time_to_debug;
	long		time_to_refactor;
	int			number_of_compiles_required;
	long		dongle_cooldown;
	t_scheduler	scheduler;
}	t_codex;

struct	s_sim;

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	int				available;
	long			available_at;
	t_heap			queue;
	struct s_sim	*sim;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	long			last_compile_start;
	long			compiles_done;
	pthread_mutex_t	state_lock;
	int				left;
	int				right;
	struct s_sim	*sim;
}	t_coder;

typedef struct s_sim
{
	t_codex			cfg;
	long			start_time;
	t_dongle		*dongles;
	t_coder			*coder;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	sim_lock;
	int				stop;
	long			seq_counter;
	pthread_t		monitor;
}	t_sim;

/*==========================| PARSER.C |==========================*/
int			is_positive_integer(const char *str);
int			validate_numbers(char **argv);
void		assign_numbers(t_codex *cfg, char **argv);
int			parse_scheduler(char *str, t_scheduler *out);
int			parse_args(int argc, char **argv, t_codex *cfg);

/*==========================| UTILS_TIME.C |==========================*/
long		now_in_ms(void);
void		precise_wait(long duration, long start_time);
int			should_stop(t_sim *sim);

/*==========================| INIT.C |==========================*/
int			init_sim(t_sim *sim);
int			init_mutexes(t_sim *sim);
void		destroy_mutexes(t_sim *sim, int count);
void		cleanup(t_sim *sim);

/*==========================| SIM.C |==========================*/
void		log_state(t_coder *coder, const char *msg);

/*==========================| CODER_ROUTINE.C |==========================*/
void		*coder_routine(void *data);

/*==========================| MONITOR.C |==========================*/
void		*monitor_routine(void *data);

/*=================| HEAP.C / HEAP_UTILS.C |=================*/
int			heap_create(t_heap *heap, int capacity, t_scheduler scheduler);
void		heap_free(t_heap *heap);
t_request	*heap_peek(t_heap *heap);
void		heap_push(t_heap *heap, t_request req);
void		heap_pop(t_heap *heap);

/*=================| ACQUIRE.C |=================*/
int			acquire_dongle(t_coder *coder, int index);
void		release_dongle(t_coder *coder, int index);

#endif
