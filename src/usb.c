/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   usb.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <unistd.h>

void	lock_both(t_dev *dev)
{
	if (dev->left < dev->right)
	{
		pthread_mutex_lock(&dev->left->lock);
		pthread_mutex_lock(&dev->right->lock);
	}
	else
	{
		pthread_mutex_lock(&dev->right->lock);
		pthread_mutex_lock(&dev->left->lock);
	}
}

void	unlock_both(t_dev *dev)
{
	pthread_mutex_unlock(&dev->left->lock);
	pthread_mutex_unlock(&dev->right->lock);
}

static int	can_take(t_usb *usb, t_dev *dev, long long now)
{
	if (usb->taken || now < usb->ready_at)
		return (0);
	if (usb->line.length == 0)
		return (0);
	return (usb->line.tickets[0].coder_number == dev->number);
}

static int	try_take_both(t_dev *dev)
{
	long long	now;
	int			success;

	lock_both(dev);
	now = now_ms();
	success = can_take(dev->left, dev, now) && can_take(dev->right, dev, now);
	if (success)
	{
		line_remove_first(&dev->left->line, dev->hub->rules.scheduler);
		line_remove_first(&dev->right->line, dev->hub->rules.scheduler);
		dev->left->taken = 1;
		dev->right->taken = 1;
	}
	unlock_both(dev);
	return (success);
}

int	take_usbs(t_dev *dev)
{
	t_ticket	ticket;
	t_rules		*rules;

	rules = &dev->hub->rules;
	ticket.coder_number = dev->number;
	ticket.asked_at = now_ms();
	ticket.burnout_at = dev->last_compile_start + rules->time_to_burnout;
	lock_both(dev);
	line_add(&dev->left->line, ticket, rules->scheduler);
	line_add(&dev->right->line, ticket, rules->scheduler);
	unlock_both(dev);
	while (is_running(dev->hub))
	{
		if (try_take_both(dev))
		{
			say(dev, "has taken a dongle");
			say(dev, "has taken a dongle");
			return (1);
		}
		usleep(500);
	}
	return (0);
}
