/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 14:46:23 by yslami            #+#    #+#             */
/*   Updated: 2025/06/03 14:29:30 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void	rot_right(t_game *data)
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

static void	rot_left_right(t_game *data, int keycode)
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
	data->text_info.move = 1;
}

void	toggle_door(t_game *g)
{
	if (g->doors.status == CLOSED)
	{
		g->doors.status = OPENING;
		g->doors.current_frame = 0;
		g->doors.last_update_time = mlx_get_time();
	}
	else if (g->doors.status == OPEN)
	{
		g->doors.status = CLOSING;
		g->doors.current_frame = g->doors.doors_count - 1;
		g->doors.last_update_time = mlx_get_time();
	}
	else if (g->doors.status == OPENING)
	{
		g->doors.status = CLOSING;
		g->doors.current_frame = g->doors.doors_count - 1 - g->doors.current_frame;
		g->doors.last_update_time = mlx_get_time();
	}
	else if (g->doors.status == CLOSING)
	{
		g->doors.status = OPENING;
		g->doors.current_frame = g->doors.doors_count - 1 - g->doors.current_frame;
		g->doors.last_update_time = mlx_get_time();
	}
}


void	update_door_animation(t_game *g)
{
	double	now = mlx_get_time();

	if (g->doors.status == OPENING)
	{
		if (now - g->doors.last_update_time >= 0.1)
		{
			g->doors.current_frame++;
			g->doors.last_update_time = now;
			if (g->doors.current_frame >= g->doors.doors_count)
			{
				g->doors.current_frame = g->doors.doors_count - 1;
				g->doors.status = OPEN;
			}
		}
	}
	else if (g->doors.status == CLOSING)
	{
		if (now - g->doors.last_update_time >= 0.1)
		{
			if (g->doors.current_frame > 0)
				g->doors.current_frame--;
			g->doors.last_update_time = now;
			if (g->doors.current_frame == 0)
				g->doors.status = CLOSED;
		}
	}
	g->text_info.move = 1;
}



void	move_shape(void *param)
{
	t_game	*data;

	data = (t_game *)param;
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
	if (mlx_is_key_down(data->mlx.mlx_ptr, MLX_KEY_O))
	{
		if (!data->door_key_down)
		{
			data->door_key_down = true;
			toggle_door(data);
		}
	}
	else
		data->door_key_down = false;
	update_door_animation(data);
	if (data->text_info.move)
		(data->text_info.move = 0, raycast(data));
}

void	move_back_and_forth(t_game *data, int keycode)
{
	if (keycode == MLX_KEY_W)
	{
		if (data->map_arr[(int)(data->pl.pos.x + data->pl.dir.x
				* MOVESPEED)][(int)data->pl.pos.y] != 1)
		{
			data->pl.pos.x += data->pl.dir.x * MOVESPEED;
			data->text_info.move = 1;
		}
		if (data->map_arr[(int)data->pl.pos.x][(int)(data->pl.pos.y
			+ data->pl.dir.y * MOVESPEED)] != 1)
		{
			data->pl.pos.y += data->pl.dir.y * MOVESPEED;
			data->text_info.move = 1;
		}
	}
	else if (keycode == MLX_KEY_S)
	{
		if (data->map_arr[(int)(data->pl.pos.x - data->pl.dir.x
				* MOVESPEED)][(int)data->pl.pos.y] != 1)
		{
			data->pl.pos.x -= data->pl.dir.x * MOVESPEED;
			data->text_info.move = 1;
		}
		if (data->map_arr[(int)data->pl.pos.x][(int)(data->pl.pos.y
			- data->pl.dir.y * MOVESPEED)] != 1)
		{
			data->pl.pos.y -= data->pl.dir.y * MOVESPEED;
			data->text_info.move = 1;
		}
	}
}

void	move_sideways(t_game *data, int keycode)
{
	if (keycode == MLX_KEY_D)
	{
		if (data->map_arr[(int)(data->pl.pos.x + data->pl.plane.x
				* MOVESPEED)][(int)data->pl.pos.y] != 1)
		{
			data->pl.pos.x += data->pl.plane.x * MOVESPEED;
			data->text_info.move = 1;
		}
		if (data->map_arr[(int)data->pl.pos.x][(int)(data->pl.pos.y
			+ data->pl.plane.y * MOVESPEED)] != 1)
		{
			data->pl.pos.y += data->pl.plane.y * MOVESPEED;
			data->text_info.move = 1;
		}
	}
	else if (keycode == MLX_KEY_A)
	{
		if (data->map_arr[(int)(data->pl.pos.x - data->pl.plane.x
				* MOVESPEED)][(int)data->pl.pos.y] != 1)
		{
			data->pl.pos.x -= data->pl.plane.x * MOVESPEED;
			data->text_info.move = 1;
		}
		if (data->map_arr[(int)data->pl.pos.x][(int)(data->pl.pos.y
			- data->pl.plane.y * MOVESPEED)] != 1)
		{
			data->pl.pos.y -= data->pl.plane.y * MOVESPEED;
			data->text_info.move = 1;
		}
	}
}
	