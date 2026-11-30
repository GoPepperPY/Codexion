/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gopiment <gopiment@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 15:32:06 by gopiment          #+#    #+#             */
/*   Updated: 2026/11/30 11:58:13 by gopiment         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	set_stop(t_sim *sim)
{
	int	counter;

	pthread_mutex_lock(&sim->sim_lock);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->sim_lock);
	counter = -1;
	while (++counter < sim->cfg.coders)
	{
		pthread_mutex_lock(&sim->dongles[counter].lock);
		pthread_cond_broadcast(&sim->dongles[counter].cond);
		pthread_mutex_unlock(&sim->dongles[counter].lock);
	}
}

static int	reached_limit(t_sim *sim, int counter)
{
	long	done;

	if (sim->cfg.number_of_compiles_required <= 0)
		return (0);
	pthread_mutex_lock(&sim->coder[counter].state_lock);
	done = sim->coder[counter].compiles_done;
	pthread_mutex_unlock(&sim->coder[counter].state_lock);
	return (done >= sim->cfg.number_of_compiles_required);
}

static int	check_burnout(t_sim *sim, int counter)
{
	long	last;
	long	now;

	pthread_mutex_lock(&sim->coder[counter].state_lock);
	last = sim->coder[counter].last_compile_start;
	pthread_mutex_unlock(&sim->coder[counter].state_lock);
	now = now_in_ms() - sim->start_time;
	if (now - last > sim->cfg.time_to_bo)
	{
		pthread_mutex_lock(&sim->print_lock);
		set_stop(sim);
		printf("%ld %d burned out\n", now, sim->coder[counter].id);
		pthread_mutex_unlock(&sim->print_lock);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *data)
{
	t_sim	*sim;
	int		counter;
	int		full;

	sim = (t_sim *)data;
	while (!should_stop(sim))
	{
		counter = -1;
		full = 1;
		while (++counter < sim->cfg.coders)
		{
			if (check_burnout(sim, counter))
				return (NULL);
			if (!reached_limit(sim, counter))
				full = 0;
		}
		if (sim->cfg.number_of_compiles_required > 0 && full)
			return (set_stop(sim), NULL);
		usleep(1000);
	}
	return (NULL);
}
