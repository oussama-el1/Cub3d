/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_helper.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 20:27:31 by yslami            #+#    #+#             */
/*   Updated: 2025/07/28 09:05:30 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_vector	get_new_cord(t_game *data, int keycode)
{
	t_vector	d;

	if (keycode == MLX_KEY_W)
	{
		d.x = data->pl.dir.x * MOVESPEED * data->text_info.delta_time;
		d.y = data->pl.dir.y * MOVESPEED * data->text_info.delta_time;
	}
	if (keycode == MLX_KEY_S)
	{
		d.x = -data->pl.dir.x * MOVESPEED * data->text_info.delta_time;
		d.y = -data->pl.dir.y * MOVESPEED * data->text_info.delta_time;
	}
	if (keycode == MLX_KEY_A)
	{
		d.x = -data->pl.plane.x * MOVESPEED * data->text_info.delta_time;
		d.y = -data->pl.plane.y * MOVESPEED * data->text_info.delta_time;
	}
	if (keycode == MLX_KEY_D)
	{
		d.x = data->pl.plane.x * MOVESPEED * data->text_info.delta_time;
		d.y = data->pl.plane.y * MOVESPEED * data->text_info.delta_time;
	}
	d.x += data->pl.pos.x;
	d.y += data->pl.pos.y;
	return (d);
}

int	can_move_to(t_game *data, double x, double y)
{
	if (data->map_arr[(int)(x + COLLISION_RADIUS)][(int)(y + \
		COLLISION_RADIUS)] == 1)
		return (0);
	if (data->map_arr[(int)(x + COLLISION_RADIUS)][(int)(y - \
		COLLISION_RADIUS)] == 1)
		return (0);
	if (data->map_arr[(int)(x - COLLISION_RADIUS)][(int)(y + \
		COLLISION_RADIUS)] == 1)
		return (0);
	if (data->map_arr[(int)(x - COLLISION_RADIUS)][(int)(y - \
		COLLISION_RADIUS)] == 1)
		return (0);
	return (1);
}
