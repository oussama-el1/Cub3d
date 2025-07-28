/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 14:46:23 by yslami            #+#    #+#             */
/*   Updated: 2025/07/28 09:04:11 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	rotate_player(t_game *data, double angle);
static void	rot_left_right(t_game *data, int keycode);
static void	move_back_and_forth(t_game *data, int keycode);
static void	move_sideways(t_game *data, int keycode);

void	move_shape(void *param)
{
	t_game	*data;

	data = (t_game *)param;
	update_time(data);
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
	if (data->text_info.move)
	{
		data->text_info.move = 0;
		raycast(data);
	}
}

static void	rotate_player(t_game *data, double angle)
{
	double	old_dir_x;
	double	old_plane_x;
	double	cos_a;
	double	sin_a;

	old_dir_x = data->pl.dir.x;
	old_plane_x = data->pl.plane.x;
	cos_a = cos(angle);
	sin_a = sin(angle);
	data->pl.dir.x = data->pl.dir.x * cos_a - data->pl.dir.y * sin_a;
	data->pl.dir.y = old_dir_x * sin_a + data->pl.dir.y * cos_a;
	data->pl.plane.x = data->pl.plane.x * cos_a - data->pl.plane.y * sin_a;
	data->pl.plane.y = old_plane_x * sin_a + data->pl.plane.y * cos_a;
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

static void	move_sideways(t_game *data, int keycode)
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
