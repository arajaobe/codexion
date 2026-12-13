/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <unistd.h>

static void	give_back_usbs(t_dev *dev)
{
	long long	ready_at;

	ready_at = now_ms() + dev->hub->rules.dongle_cooldown;
	lock_both(dev);
	dev->left->taken = 0;
	dev->left->ready_at = ready_at;
	dev->right->taken = 0;
	dev->right->ready_at = ready_at;
	unlock_both(dev);
}

static void	compile(t_dev *dev)
{
	pthread_mutex_lock(&dev->hub->run_lock);
	dev->last_compile_start = now_ms();
	pthread_mutex_unlock(&dev->hub->run_lock);
	say(dev, "is compiling");
	wait_ms(dev->hub, dev->hub->rules.time_to_compile);
	give_back_usbs(dev);
	pthread_mutex_lock(&dev->hub->run_lock);
	dev->compiles_done++;
	pthread_mutex_unlock(&dev->hub->run_lock);
}

static void	*lonely_coder(t_dev *dev)
{
	say(dev, "has taken a dongle");
	while (is_running(dev->hub))
		usleep(500);
	return (NULL);
}

void	*coder_life(void *arg)
{
	t_dev	*dev;
	t_rules	*rules;

	dev = (t_dev *)arg;
	rules = &dev->hub->rules;
	if (dev->left == dev->right)
		return (lonely_coder(dev));
	if (dev->number % 2 == 0)
		usleep(1000);
	while (dev->compiles_done < rules->number_of_compiles_required
		&& take_usbs(dev))
	{
		compile(dev);
		say(dev, "is debugging");
		wait_ms(dev->hub, rules->time_to_debug);
		say(dev, "is refactoring");
		wait_ms(dev->hub, rules->time_to_refactor);
	}
	return (NULL);
}
