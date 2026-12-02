/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gopiment <gopiment@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 12:34:03 by gopiment          #+#    #+#             */
/*   Updated: 2026/12/02 15:09:33 by gopiment         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static t_request	make_request(t_coder *coder)
{
	t_request	req;

	req.coder_id = coder->id;
	pthread_mutex_lock(&coder->sim->sim_lock);
	req.seq = coder->sim->seq_counter++;
	pthread_mutex_unlock(&coder->sim->sim_lock);
	pthread_mutex_lock(&coder->state_lock);
	req.deadline = coder->last_compile_start + coder->sim->cfg.time_to_bo;
	pthread_mutex_unlock(&coder->state_lock);
	return (req);
}

static void	wait_turn(t_dongle *dongle, t_coder *coder)
{
	struct timespec	ts;
	long			at;

	while (!should_stop(coder->sim))
	{
		if (dongle->available
			&& heap_peek(&dongle->queue)->coder_id == coder->id)
		{
			at = dongle->available_at;
			if (now_in_ms() >= at)
				return ;
			ts.tv_sec = at / 1000;
			ts.tv_nsec = (at % 1000) * 1000000;
			pthread_cond_timedwait(&dongle->cond, &dongle->lock, &ts);
		}
		else
			pthread_cond_wait(&dongle->cond, &dongle->lock);
	}
}

int	acquire_dongle(t_coder *coder, int index)
{
	t_dongle	*dongle;
	t_request	req;

	dongle = &coder->sim->dongles[index];
	req = make_request(coder);
	pthread_mutex_lock(&dongle->lock);
	heap_push(&dongle->queue, req);
	wait_turn(dongle, coder);
	if (should_stop(coder->sim))
		return (pthread_mutex_unlock(&dongle->lock), 0);
	heap_pop(&dongle->queue);
	dongle->available = 0;
	pthread_mutex_unlock(&dongle->lock);
	log_state(coder, "has taken a dongle");
	return (1);
}

void	release_dongle(t_coder *coder, int index)
{
	t_dongle	*dongle;

	dongle = &coder->sim->dongles[index];
	pthread_mutex_lock(&dongle->lock);
	dongle->available = 1;
	dongle->available_at = now_in_ms() + coder->sim->cfg.dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->lock);
}
