/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <string.h>

static int	parse_number(char *text, int *out)
{
	long long	value;
	int			i;

	if (text[0] == '\0')
		return (0);
	value = 0;
	i = 0;
	while (text[i] != '\0')
	{
		if (text[i] < '0' || text[i] > '9')
			return (0);
		value = value * 10 + (text[i] - '0');
		if (value > 2147483647)
			return (0);
		i++;
	}
	*out = (int)value;
	return (1);
}

int	parse_args(char **argv, t_rules *rules)
{
	if (!parse_number(argv[1], &rules->number_of_coders)
		|| !parse_number(argv[2], &rules->time_to_burnout)
		|| !parse_number(argv[3], &rules->time_to_compile)
		|| !parse_number(argv[4], &rules->time_to_debug)
		|| !parse_number(argv[5], &rules->time_to_refactor)
		|| !parse_number(argv[6], &rules->number_of_compiles_required)
		|| !parse_number(argv[7], &rules->dongle_cooldown))
		return (0);
	if (rules->number_of_coders < 1 || rules->number_of_coders > 400)
		return (0);
	if (strcmp(argv[8], "fifo") == 0)
		rules->scheduler = policy_fifo;
	else if (strcmp(argv[8], "edf") == 0)
		rules->scheduler = policy_edf;
	else
		return (0);
	return (1);
}
