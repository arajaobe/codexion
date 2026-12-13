/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clock.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <sys/time.h>
#include <unistd.h>

long long	now_ms(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((long long)time.tv_sec * 1000 + time.tv_usec / 1000);
}

void	wait_ms(t_hub *hub, long long ms)
{
	long long	end;

	end = now_ms() + ms;
	while (now_ms() < end && is_running(hub))
		usleep(500);
}

int	is_running(t_hub *hub)
{
	int	running;

	pthread_mutex_lock(&hub->run_lock);
	running = hub->running;
	pthread_mutex_unlock(&hub->run_lock);
	return (running);
}

void	stop_running(t_hub *hub)
{
	pthread_mutex_lock(&hub->run_lock);
	hub->running = 0;
	pthread_mutex_unlock(&hub->run_lock);
}
