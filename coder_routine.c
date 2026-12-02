/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gopiment <gopiment@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 15:32:17 by gopiment          #+#    #+#             */
/*   Updated: 2026/12/02 14:47:03 by gopiment         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	set_order(t_coder *coder, int *first, int *second)
{
	if (coder->left < coder->right)
	{
		*first = coder->left;
		*second = coder->right;
	}
	else
	{
		*first = coder->right;
		*second = coder->left;
	}
}

static int	take_dongles(t_coder *coder, int first, int second)
{
	if (!acquire_dongle(coder, first))
		return (0);
	if (!acquire_dongle(coder, second))
		return (0);
	return (1);
}

static void	compile_phase(t_coder *coder, int first, int second)
{
	pthread_mutex_lock(&coder->state_lock);
	coder->last_compile_start = now_in_ms() - coder->sim->start_time;
	pthread_mutex_unlock(&coder->state_lock);
	log_state(coder, "is compiling");
	precise_wait(coder->sim->cfg.time_to_compile, coder->sim->start_time);
	release_dongle(coder, first);
	release_dongle(coder, second);
	pthread_mutex_lock(&coder->state_lock);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->state_lock);
}

static void	*solo_coder(t_coder *coder)
{
	if (acquire_dongle(coder, coder->left))
	{
		while (!should_stop(coder->sim))
			usleep(200);
		release_dongle(coder, coder->left);
	}
	return (NULL);
}

void	*coder_routine(void *data)
{
	t_coder	*coder;
	int		first;
	int		second;

	coder = (t_coder *)data;
	set_order(coder, &first, &second);
	if (coder->left == coder->right)
		return (solo_coder(coder));
	while (!should_stop(coder->sim))
	{
		if (!take_dongles(coder, first, second))
			break ;
		compile_phase(coder, first, second);
		log_state(coder, "is debugging");
		precise_wait(coder->sim->cfg.time_to_debug, coder->sim->start_time);
		log_state(coder, "is refactoring");
		precise_wait(coder->sim->cfg.time_to_refactor, coder->sim->start_time);
	}
	return (NULL);
}
