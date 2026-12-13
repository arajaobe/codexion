/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arajaobe <arajaobe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:40:00 by arajaobe          #+#    #+#             */
/*   Updated: 2026/12/13 21:40:00 by arajaobe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
# define MAIN_H

# include <pthread.h>

typedef enum e_policy
{
	policy_fifo,
	policy_edf
}				t_policy;

typedef struct s_rules
{
	int			number_of_coders;
	int			time_to_burnout;
	int			time_to_compile;
	int			time_to_debug;
	int			time_to_refactor;
	int			number_of_compiles_required;
	int			dongle_cooldown;
	t_policy	scheduler;
}				t_rules;

typedef struct s_ticket
{
	int			coder_number;
	long long	asked_at;
	long long	burnout_at;
}				t_ticket;

typedef struct s_line
{
	t_ticket	*tickets;
	int			length;
	int			max_length;
}				t_line;

typedef struct s_usb
{
	pthread_mutex_t	lock;
	int				taken;
	long long		ready_at;
	t_line			line;
}				t_usb;

typedef struct s_dev
{
	int				number;
	int				compiles_done;
	long long		last_compile_start;
	t_usb			*left;
	t_usb			*right;
	pthread_t		thread;
	struct s_hub	*hub;
}				t_dev;

typedef struct s_hub
{
	t_rules			rules;
	t_dev			*devs;
	t_usb			*usbs;
	t_ticket		*all_tickets;
	int				running;
	long long		start_ms;
	pthread_mutex_t	run_lock;
	pthread_mutex_t	print_lock;
	pthread_t		watcher;
}				t_hub;

int			parse_args(char **argv, t_rules *rules);

int			setup_hub(t_hub *hub, t_rules *rules);
void		cleanup_hub(t_hub *hub);

int			run_hub(t_hub *hub);

long long	now_ms(void);
void		wait_ms(t_hub *hub, long long ms);
int			is_running(t_hub *hub);
void		stop_running(t_hub *hub);

void		say(t_dev *dev, char *text);
void		say_burned_out(t_dev *dev);
void		print_error(char *text);

void		line_add(t_line *line, t_ticket ticket, t_policy policy);
void		line_remove_first(t_line *line, t_policy policy);

void		lock_both(t_dev *dev);
void		unlock_both(t_dev *dev);
int			take_usbs(t_dev *dev);

void		*coder_life(void *arg);

void		*watcher_life(void *arg);

#endif
