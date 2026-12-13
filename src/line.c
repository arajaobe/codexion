/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static int	comes_first(t_ticket a, t_ticket b, t_policy policy)
{
	if (policy == policy_edf && a.burnout_at != b.burnout_at)
		return (a.burnout_at < b.burnout_at);
	if (a.asked_at != b.asked_at)
		return (a.asked_at < b.asked_at);
	return (a.coder_number < b.coder_number);
}

static void	swap_tickets(t_ticket *a, t_ticket *b)
{
	t_ticket	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	line_add(t_line *line, t_ticket ticket, t_policy policy)
{
	int	child;
	int	parent;

	if (line->length == line->max_length)
		return ;
	child = line->length;
	line->tickets[child] = ticket;
	line->length++;
	while (child > 0)
	{
		parent = (child - 1) / 2;
		if (!comes_first(line->tickets[child], line->tickets[parent], policy))
			return ;
		swap_tickets(&line->tickets[child], &line->tickets[parent]);
		child = parent;
	}
}

static void	move_down(t_line *line, int parent, t_policy policy)
{
	int	best;
	int	child;

	while (1)
	{
		best = parent;
		child = parent * 2 + 1;
		if (child < line->length
			&& comes_first(line->tickets[child], line->tickets[best], policy))
			best = child;
		child++;
		if (child < line->length
			&& comes_first(line->tickets[child], line->tickets[best], policy))
			best = child;
		if (best == parent)
			return ;
		swap_tickets(&line->tickets[parent], &line->tickets[best]);
		parent = best;
	}
}

void	line_remove_first(t_line *line, t_policy policy)
{
	if (line->length == 0)
		return ;
	line->length--;
	line->tickets[0] = line->tickets[line->length];
	move_down(line, 0, policy);
}
