/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <stdlib.h>

static void	setup_usbs(t_hub *hub)
{
	int	i;

	i = 0;
	while (i < hub->rules.number_of_coders)
	{
		pthread_mutex_init(&hub->usbs[i].lock, NULL);
		hub->usbs[i].taken = 0;
		hub->usbs[i].ready_at = 0;
		hub->usbs[i].line.tickets = &hub->all_tickets[i * 2];
		hub->usbs[i].line.length = 0;
		hub->usbs[i].line.max_length = 2;
		i++;
	}
}

static void	setup_devs(t_hub *hub)
{
	int	count;
	int	i;

	count = hub->rules.number_of_coders;
	i = 0;
	while (i < count)
	{
		hub->devs[i].number = i + 1;
		hub->devs[i].compiles_done = 0;
		hub->devs[i].last_compile_start = 0;
		hub->devs[i].left = &hub->usbs[i];
		hub->devs[i].right = &hub->usbs[(i + 1) % count];
		hub->devs[i].hub = hub;
		i++;
	}
}

int	setup_hub(t_hub *hub, t_rules *rules)
{
	int	count;

	hub->rules = *rules;
	count = rules->number_of_coders;
	hub->devs = malloc(sizeof(t_dev) * count);
	hub->usbs = malloc(sizeof(t_usb) * count);
	hub->all_tickets = malloc(sizeof(t_ticket) * count * 2);
	if (!hub->devs || !hub->usbs || !hub->all_tickets)
	{
		free(hub->devs);
		free(hub->usbs);
		free(hub->all_tickets);
		return (0);
	}
	hub->running = 1;
	pthread_mutex_init(&hub->run_lock, NULL);
	pthread_mutex_init(&hub->print_lock, NULL);
	setup_usbs(hub);
	setup_devs(hub);
	return (1);
}

void	cleanup_hub(t_hub *hub)
{
	int	i;

	i = 0;
	while (i < hub->rules.number_of_coders)
	{
		pthread_mutex_destroy(&hub->usbs[i].lock);
		i++;
	}
	pthread_mutex_destroy(&hub->run_lock);
	pthread_mutex_destroy(&hub->print_lock);
	free(hub->devs);
	free(hub->usbs);
	free(hub->all_tickets);
}
