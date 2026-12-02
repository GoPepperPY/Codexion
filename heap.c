/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gopiment <gopiment@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 14:50:12 by gopiment          #+#    #+#             */
/*   Updated: 2026/12/02 16:51:27 by gopiment         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	swap(t_request *ticket1, t_request *ticket2)
{
	t_request	tmp;

	tmp = *ticket1;
	*ticket1 = *ticket2;
	*ticket2 = tmp;
}

int	higher_priority(t_heap *heap, t_request *ticket1, t_request *ticket2)
{
	if (heap->scheduler == EDF)
	{
		if (ticket1->deadline != ticket2->deadline)
			return (ticket1->deadline < ticket2->deadline);
		if (ticket1->seq != ticket2->seq)
			return (ticket1->seq < ticket2->seq);
		return (ticket1->coder_id < ticket2->coder_id);
	}
	return (ticket1->seq < ticket2->seq);
}

void	heap_push(t_heap *heap, t_request req)
{
	int	counter;
	int	parent;

	heap->data[heap->size] = req;
	counter = heap->size;
	heap->size++;
	while (counter > 0)
	{
		parent = (counter - 1) / 2;
		if (!higher_priority(heap, &heap->data[counter], &heap->data[parent]))
			break ;
		swap(&heap->data[counter], &heap->data[parent]);
		counter = parent;
	}
}

void	heap_pop(t_heap *heap)
{
	if (heap->size == 0)
		return ;
	heap->size--;
	heap->data[0] = heap->data[heap->size];
}