/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 14:32:32 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/06/16 14:32:34 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

void	toggle_door(t_game *g)
{
	if (g->doors.status == CLOSED)
	{
		g->doors.status = OPENING;
		g->doors.c_frame = 0;
	}
	else if (g->doors.status == OPEN)
	{
		g->doors.status = CLOSING;
		g->doors.c_frame = g->doors.doors_count - 1;
	}
	else if (g->doors.status == OPENING)
	{
		g->doors.status = CLOSING;
		g->doors.c_frame = (g->doors.doors_count - 1)
			- g->doors.c_frame;
	}
	else if (g->doors.status == CLOSING)
	{
		g->doors.status = OPENING;
		g->doors.c_frame = (g->doors.doors_count - 1)
			- g->doors.c_frame;
	}
	g->doors.last_update_time = mlx_get_time();
}

static void	opening_handler(t_game *g, double time)
{
	if (time - g->doors.last_update_time >= 0.1)
	{
		g->doors.c_frame++;
		g->doors.last_update_time = time;
		if (g->doors.c_frame >= g->doors.doors_count)
		{
			g->doors.c_frame = g->doors.doors_count - 1;
			g->doors.status = OPEN;
		}
	}
}

static void	closing_handler(t_game *g, double time)
{
	if (time - g->doors.last_update_time >= 0.1)
	{
		if (g->doors.c_frame > 0)
			g->doors.c_frame--;
		g->doors.last_update_time = time;
		if (g->doors.c_frame == 0)
			g->doors.status = CLOSED;
	}
}

void	update_door_animation(t_game *g)
{
	double	now;

	now = mlx_get_time();
	if (g->doors.status == OPENING)
		opening_handler(g, now);
	else if (g->doors.status == CLOSING)
		closing_handler(g, now);
	g->text_info.move = 1;
}
