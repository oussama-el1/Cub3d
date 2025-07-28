/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 14:46:23 by yslami            #+#    #+#             */
/*   Updated: 2025/07/28 10:34:03 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

int	can_move_to(t_game *data, double x, double y)
{
	if ((data->map_arr[(int)(x + COLLISION_RADIUS)] \
			[(int)(y + COLLISION_RADIUS)] == 1)
		|| (data->map_arr[(int)(x + COLLISION_RADIUS)] \
			[(int)(y - COLLISION_RADIUS)] == 1)
		|| (data->map_arr[(int)(x - COLLISION_RADIUS)] \
			[(int)(y + COLLISION_RADIUS)] == 1)
		|| (data->map_arr[(int)(x - COLLISION_RADIUS)] \
			[(int)(y - COLLISION_RADIUS)] == 1))
		return (0);
	if (data->doors.status == CLOSED)
	{
		if ((data->map_arr[(int)(x + COLLISION_RADIUS)] \
			[(int)(y + COLLISION_RADIUS)] == 2)
			|| (data->map_arr[(int)(x + COLLISION_RADIUS)] \
				[(int)(y - COLLISION_RADIUS)] == 2)
			|| (data->map_arr[(int)(x - COLLISION_RADIUS)] \
				[(int)(y + COLLISION_RADIUS)] == 2)
			|| (data->map_arr[(int)(x - COLLISION_RADIUS)] \
				[(int)(y - COLLISION_RADIUS)] == 2))
			return (0);
	}
	return (1);
}

static void	handle_mouse_rotation(t_game *data)
{
	int		curr_x;
	int		delta_x;
	double	angle;
	int32_t	var;

	var = 0;
	mlx_get_mouse_pos(data->mlx.mlx_ptr, &curr_x, &var);
	delta_x = curr_x - (WIDTH / 2);
	if (delta_x == 0)
		return ;
	angle = -delta_x * 0.0015;
	rotate_player(data, angle);
	if (angle > 0)
		data->text_info.turn_dir = -1;
	else
		data->text_info.turn_dir = 1;
	data->text_info.rot += angle * (180.0 / M_PI);
	data->text_info.move = 1;
	mlx_set_mouse_pos(data->mlx.mlx_ptr, (WIDTH / 2), HEIGHT / 2);
}

void	move_shape(void *param)
{
	t_game	*data;

	data = (t_game *)param;
	update_time(data);
	check_keys(data);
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
	handle_mouse_rotation(data);
	gun_animation(data);
	if (data->text_info.move)
	{
		data->text_info.move = 0;
		raycast(data);
	}
}

void	rotate_player(t_game *data, double angle)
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
