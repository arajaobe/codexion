/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static int	start_coders(t_hub *hub)
{
	int	i;

	i = 0;
	while (i < hub->rules.number_of_coders)
	{
		if (pthread_create(&hub->devs[i].thread, NULL, coder_life,
				&hub->devs[i]) != 0)
			return (i);
		i++;
	}
	return (i);
}

static void	join_coders(t_hub *hub, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(hub->devs[i].thread, NULL);
		i++;
	}
}

static void	start_clock(t_hub *hub)
{
	int	i;

	hub->start_ms = now_ms();
	i = 0;
	while (i < hub->rules.number_of_coders)
	{
		hub->devs[i].last_compile_start = hub->start_ms;
		i++;
	}
}

int	run_hub(t_hub *hub)
{
	int	started;

	start_clock(hub);
	started = start_coders(hub);
	if (started < hub->rules.number_of_coders
		|| pthread_create(&hub->watcher, NULL, watcher_life, hub) != 0)
	{
		print_error("could not create a thread");
		stop_running(hub);
		join_coders(hub, started);
		return (0);
	}
	pthread_join(hub->watcher, NULL);
	join_coders(hub, started);
	return (1);
}
