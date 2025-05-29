/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 20:57:06 by yslami            #+#    #+#             */
/*   Updated: 2025/05/29 22:35:31 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	ray_init(t_game *data, int x);
static void	update_start_end_draw(t_game *data);

void	raycast(void *param)
{
	static int i;

	printf("%d\n", i++);
	t_game	*data;
	int		x;

	data = (t_game *)param;
	x = 0;
	while (x < WIDTH)
	{
		ray_init(data, x);
		update_start_end_draw(data);
		draw_text(data, x);
		x++;
	}
}

static void	ray_init(t_game *data, int x)
{
	data->dda.rcst.camera_x = 2.0 * x / (double)WIDTH - 1;
	data->dda.rcst.ray.x = data->pl.dir.x + (data->pl.plane.x * data->dda.rcst.camera_x);
	data->dda.rcst.ray.y = data->pl.dir.y + (data->pl.plane.y * data->dda.rcst.camera_x);
	dda_func(data);
	data->dda.line_height = (int)HEIGHT / data->dda.perp_wall_dist;
}

static void	update_start_end_draw(t_game *data)
{
	data->dda.draw_start = (int)(HEIGHT / 2.0) - (int)(data->dda.line_height / 2.0);
	if (data->dda.draw_start < 0)
			data->dda.draw_start = 0;
	data->dda.draw_end = (int)(HEIGHT / 2.0) + (int)(data->dda.line_height / 2.0);
	if (data->dda.draw_end >= HEIGHT)
		data->dda.draw_end = HEIGHT - 1;
}
