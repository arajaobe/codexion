/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   watcher.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <unistd.h>

static int	has_burned_out(t_dev *dev, t_rules *rules)
{
	int	burned;

	burned = 0;
	pthread_mutex_lock(&dev->hub->run_lock);
	if (dev->compiles_done < rules->number_of_compiles_required
		&& now_ms() >= dev->last_compile_start + rules->time_to_burnout)
		burned = 1;
	pthread_mutex_unlock(&dev->hub->run_lock);
	return (burned);
}

static int	all_finished(t_hub *hub, t_rules *rules)
{
	int	finished;
	int	i;

	finished = 1;
	pthread_mutex_lock(&hub->run_lock);
	i = 0;
	while (i < rules->number_of_coders)
	{
		if (hub->devs[i].compiles_done < rules->number_of_compiles_required)
			finished = 0;
		i++;
	}
	pthread_mutex_unlock(&hub->run_lock);
	return (finished);
}

void	*watcher_life(void *arg)
{
	t_hub	*hub;
	int		i;

	hub = (t_hub *)arg;
	while (is_running(hub))
	{
		i = 0;
		while (i < hub->rules.number_of_coders)
		{
			if (has_burned_out(&hub->devs[i], &hub->rules))
			{
				say_burned_out(&hub->devs[i]);
				return (NULL);
			}
			i++;
		}
		if (all_finished(hub, &hub->rules))
			stop_running(hub);
		usleep(1000);
	}
	return (NULL);
}
