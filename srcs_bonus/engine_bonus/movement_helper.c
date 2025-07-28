/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_helper.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 20:27:31 by yslami            #+#    #+#             */
/*   Updated: 2025/07/28 10:25:08 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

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

static void	rot_left_right(t_game *data, int keycode)
{
	double	angle;

	if (keycode == MLX_KEY_LEFT)
		angle = ROTSPEED;
	else if (keycode == MLX_KEY_RIGHT)
		angle = -ROTSPEED;
	else
		return ;
	if (angle > 0)
		data->text_info.turn_dir = 1;
	else
		data->text_info.turn_dir = -1;
	data->text_info.rot += angle * (180.0 / M_PI);
	rotate_player(data, angle);
	data->text_info.move = 1;
}

static void	move_back_and_forth(t_game *data, int keycode)
{
	t_vector	d;

	d = get_new_cord(data, keycode);
	if (can_move_to(data, d.x, d.y))
	{
		data->pl.pos.x = d.x;
		data->pl.pos.y = d.y;
	}
	else
	{
		if (can_move_to(data, d.x, data->pl.pos.y))
			data->pl.pos.x = d.x;
		if (can_move_to(data, data->pl.pos.x, d.y))
			data->pl.pos.y = d.y;
	}
	data->text_info.move = 1;
}

void	check_keys(t_game *data)
{
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_ESCAPE))
		exit_game();
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_W))
		move_back_and_forth(data, MLX_KEY_W);
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_S))
		move_back_and_forth(data, MLX_KEY_S);
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_D))
		move_sideways(data, MLX_KEY_D);
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_A))
		move_sideways(data, MLX_KEY_A);
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_LEFT))
		rot_left_right(data, MLX_KEY_LEFT);
	else if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_RIGHT))
		rot_left_right(data, MLX_KEY_RIGHT);
}

void	move_sideways(t_game *data, int keycode)
{
	t_vector	d;

	d = get_new_cord(data, keycode);
	if (can_move_to(data, d.x, d.y))
	{
		data->pl.pos.x = d.x;
		data->pl.pos.y = d.y;
	}
	else
	{
		if (can_move_to(data, d.x, data->pl.pos.y))
			data->pl.pos.x = d.x;
		if (can_move_to(data, data->pl.pos.x, d.y))
			data->pl.pos.y = d.y;
	}
	data->text_info.move = 1;
}
