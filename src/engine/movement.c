/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 14:46:23 by yslami            #+#    #+#             */
/*   Updated: 2025/05/28 22:23:11 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	rot_right(t_data *data)
{
	double	olddirx;
	double	oldplanex;

	if (data->text_info.mouse_move)
	{
		data->text_info.mouse_move = 0;
		data->text_info.keycode_rotate = -1;
	}
	data->text_info.turn_direction = -1;
	data->text_info.rot = data->text_info.rot + \
		data->text_info.turn_direction * (ROTSPEED * 180 / M_PI);
	olddirx = data->pl.dir.x;
	data->pl.dir.x = data->pl.dir.x * cos(-ROTSPEED)
		- data->pl.dir.y * sin(-ROTSPEED);
	data->pl.dir.y = olddirx * sin(-ROTSPEED) + data->pl.dir.y * cos(-ROTSPEED);
	oldplanex = data->pl.plane.x;
	data->pl.plane.x = data->pl.plane.x * cos(-ROTSPEED)
		- data->pl.plane.y * sin(-ROTSPEED);
	data->pl.plane.y = oldplanex * sin(-ROTSPEED)
		+ data->pl.plane.y * cos(-ROTSPEED);
}

static void	rot_left_right(t_data *data, int keycode)
{
	double	olddirx;
	double	oldplanex;

	if (keycode == MLX_KEY_RIGHT)
		rot_right(data);
	else
	{
		if (data->text_info.mouse_move)
		{
			data->text_info.mouse_move = 0;
			data->text_info.keycode_rotate = -1;
		}
		data->text_info.turn_direction = 1;
		data->text_info.rot = data->text_info.rot + \
			data->text_info.turn_direction * (ROTSPEED * 180 / M_PI);
		olddirx = data->pl.dir.x;
		data->pl.dir.x = data->pl.dir.x * cos(ROTSPEED) - data->pl.dir.y * sin(ROTSPEED);
		data->pl.dir.y = olddirx * sin(ROTSPEED) + data->pl.dir.y * cos(ROTSPEED);
		oldplanex = data->pl.plane.x;
		data->pl.plane.x = data->pl.plane.x * cos(ROTSPEED)
			- data->pl.plane.y * sin(ROTSPEED);
		data->pl.plane.y = oldplanex * sin(ROTSPEED)
			+ data->pl.plane.y * cos(ROTSPEED);
	}
}

void	move_shape(void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_ESCAPE))
		exit(0);
	// Forward (W)
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_W))
		move_back_and_forth(data, MLX_KEY_W);

	// Backward (S)
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_S))
		move_back_and_forth(data, MLX_KEY_S);

	// Right (D)
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_D))
		move_sideways(data, MLX_KEY_D);

	// Left (A)
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_A))
		move_sideways(data, MLX_KEY_A);

	// rot
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_LEFT))
		rot_left_right(data, MLX_KEY_LEFT);
	else if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_RIGHT))
		rot_left_right(data, MLX_KEY_RIGHT);
}

void	move_back_and_forth(t_data *data, int keycode)
{
	if (keycode == MLX_KEY_W)
	{
		if (data->map_arr[(int)(data->pl.pos.x + data->pl.dir.x
				* MOVESPEED)][(int)data->pl.pos.y] != 1)
			data->pl.pos.x += data->pl.dir.x * MOVESPEED;
		if (data->map_arr[(int)data->pl.pos.x][(int)(data->pl.pos.y
			+ data->pl.dir.y * MOVESPEED)] != 1)
			data->pl.pos.y += data->pl.dir.y * MOVESPEED;
	}
	else if (keycode == MLX_KEY_S)
	{
		if (data->map_arr[(int)(data->pl.pos.x - data->pl.dir.x
				* MOVESPEED)][(int)data->pl.pos.y] == 0)
			data->pl.pos.x -= data->pl.dir.x * MOVESPEED;
		if (data->map_arr[(int)data->pl.pos.x][(int)(data->pl.pos.y
			- data->pl.dir.y * MOVESPEED)] == 0)
			data->pl.pos.y -= data->pl.dir.y * MOVESPEED;
	}
}

void	move_sideways(t_data *data, int keycode)
{
	if (keycode == MLX_KEY_D)
	{
		if (data->map_arr[(int)(data->pl.pos.x + data->pl.plane.x
				* MOVESPEED)][(int)data->pl.pos.y] == 0)
			data->pl.pos.x += data->pl.plane.x * MOVESPEED;
		if (data->map_arr[(int)data->pl.pos.x][(int)(data->pl.pos.y
			+ data->pl.plane.y * MOVESPEED)] == 0)
			data->pl.pos.y += data->pl.plane.y * MOVESPEED;
	}
	else if (keycode == MLX_KEY_A)
	{
		if (data->map_arr[(int)(data->pl.pos.x - data->pl.plane.x
				* MOVESPEED)][(int)data->pl.pos.y] == 0)
			data->pl.pos.x -= data->pl.plane.x * MOVESPEED;
		if (data->map_arr[(int)data->pl.pos.x][(int)(data->pl.pos.y
			- data->pl.plane.y * MOVESPEED)] == 0)
			data->pl.pos.y -= data->pl.plane.y * MOVESPEED;
	}
}
