/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 22:12:05 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

int	main(int argc, char **argv)
{
	t_rules	rules;
	t_hub	hub;
	int		success;

	if (argc != 9)
	{
		print_error("expected 8 arguments");
		return (1);
	}
	if (!parse_args(argv, &rules))
	{
		print_error("invalid arguments");
		return (1);
	}
	if (!setup_hub(&hub, &rules))
	{
		print_error("out of memory");
		return (1);
	}
	success = run_hub(&hub);
	cleanup_hub(&hub);
	if (!success)
		return (1);
	return (0);
}
