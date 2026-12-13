/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <stdio.h>

void	say(t_dev *dev, char *text)
{
	t_hub	*hub;

	hub = dev->hub;
	pthread_mutex_lock(&hub->print_lock);
	if (is_running(hub))
		printf("%lld %d %s\n", now_ms() - hub->start_ms, dev->number, text);
	pthread_mutex_unlock(&hub->print_lock);
}

void	say_burned_out(t_dev *dev)
{
	t_hub	*hub;

	hub = dev->hub;
	pthread_mutex_lock(&hub->print_lock);
	stop_running(hub);
	printf("%lld %d burned out\n", now_ms() - hub->start_ms, dev->number);
	pthread_mutex_unlock(&hub->print_lock);
}

void	print_error(char *text)
{
	fprintf(stderr, "Error: %s\n", text);
}
