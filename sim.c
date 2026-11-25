/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gopiment <gopiment@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 15:32:32 by gopiment          #+#    #+#             */
/*   Updated: 2026/11/18 11:34:18 by gopiment         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_state(t_coder *coder, const char *msg)
{
	long	ts;

	pthread_mutex_lock(&coder->sim->print_lock);
	ts = now_in_ms() - coder->sim->start_time;
	if (should_stop(coder->sim))
	{
		pthread_mutex_unlock(&coder->sim->print_lock);
		return ;
	}
	printf("%ld %d %s\n", ts, coder->id, msg);
	pthread_mutex_unlock(&coder->sim->print_lock);
}
