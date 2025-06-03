/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 13:06:39 by yslami            #+#    #+#             */
/*   Updated: 2025/06/03 02:44:14 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void	calcul_sidedest(t_game *data)
{
	if (data->dda.rcst.ray.x > 0)
	{
		data->dda.step_x = 1;
		data->dda.side_dist.x = (1 + data->dda.map_x - data->pl.pos.x) * \
			data->dda.delta_dist.x;
	}
	else
	{
		data->dda.step_x = -1;
		data->dda.side_dist.x = (data->pl.pos.x - data->dda.map_x) * \
			data->dda.delta_dist.x;
	}
	if (data->dda.rcst.ray.y > 0)
	{
		data->dda.step_y = 1;
		data->dda.side_dist.y = (1 + data->dda.map_y - data->pl.pos.y) * \
			data->dda.delta_dist.y;
	}
	else
	{
		data->dda.step_y = -1;
		data->dda.side_dist.y = (data->pl.pos.y - data->dda.map_y) * \
			data->dda.delta_dist.y;
	}
}

static void	dda_init(t_game *data)
{
	data->dda.map_x = (int)data->pl.pos.x;
	data->dda.map_y = (int)data->pl.pos.y;
	data->dda.delta_dist.x = 1e30;
	if (data->dda.delta_dist.x)
		data->dda.delta_dist.x = fabs(1 / data->dda.rcst.ray.x);
	data->dda.delta_dist.y = 1e30;
	if (data->dda.delta_dist.y)
		data->dda.delta_dist.y = fabs(1 / data->dda.rcst.ray.y);
	calcul_sidedest(data);
}

void	dda_func(t_game *data)
{
	dda_init(data);
	data->dda.hit = 0;
	data->dda.door_hit = 0;
	while (!data->dda.hit)
	{
		if (data->dda.side_dist.x < data->dda.side_dist.y)
		{
			data->dda.side_dist.x += data->dda.delta_dist.x;
			data->dda.map_x += data->dda.step_x;
			data->dda.side = X;
		}
		else
		{
			data->dda.side_dist.y += data->dda.delta_dist.y;
			data->dda.map_y += data->dda.step_y;
			data->dda.side = Y;
		}
		if (data->map_arr[data->dda.map_x][data->dda.map_y] == 1)
			data->dda.hit = 1;
		else if (data->map_arr[data->dda.map_x][data->dda.map_y] == 2)
		{
			data->dda.door_hit = 1;
			data->dda.door_x = data->dda.map_x;
			data->dda.door_y = data->dda.map_y;
			data->dda.door_dist = (data->dda.side == X) ?
				data->dda.side_dist.x - data->dda.delta_dist.x :
				data->dda.side_dist.y - data->dda.delta_dist.y;

			if (data->doors.status == CLOSED)
			{
				data->dda.hit = 2;
				break;
			}
		}
	}
	if (data->dda.side == X)
		data->dda.perp_wall_dist = data->dda.side_dist.x - data->dda.delta_dist.x;
	else
		data->dda.perp_wall_dist = data->dda.side_dist.y - data->dda.delta_dist.y;
}

