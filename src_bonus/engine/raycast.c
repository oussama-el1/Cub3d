/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: root <root@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 20:57:06 by yslami            #+#    #+#             */
/*   Updated: 2025/06/09 23:32:21 by root             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void	ray_init(t_game *data, int x);

void	raycast(void *param)
{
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
	mini_map(data);
}

static void	ray_init(t_game *data, int x)
{
	data->dda.rcst.camera_x = 2.0 * x / (double)WIDTH - 1;
	data->dda.rcst.ray.x = data->pl.dir.x + (data->pl.plane.x
			* data->dda.rcst.camera_x);
	data->dda.rcst.ray.y = data->pl.dir.y + (data->pl.plane.y
			* data->dda.rcst.camera_x);
	dda_func(data);
	data->dda.line_height = (int)HEIGHT / data->dda.perp_wall_dist;
}

void	update_start_end_draw(t_game *data)
{
	data->dda.draw_start = (int)(HEIGHT / 2.0)
		- (int)(data->dda.line_height / 2.0);
	if (data->dda.draw_start < 0)
		data->dda.draw_start = 0;
	data->dda.draw_end = (int)(HEIGHT / 2.0)
		+ (int)(data->dda.line_height / 2.0);
	if (data->dda.draw_end >= HEIGHT)
		data->dda.draw_end = HEIGHT - 1;
}

void	draw_limits(t_game *data, int x)
{
	uint32_t	floor_col;
	uint32_t	ceil_col;
	int			y;

	floor_col = get_rgba(data->floor);
	ceil_col = get_rgba(data->ceiling);
	y = 0;
	while (y < data->dda.draw_start)
	{
		if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
			mlx_put_pixel(data->mlx.img, x, y, ceil_col);
		y++;
	}
	while (y < HEIGHT)
	{
		if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
			mlx_put_pixel(data->mlx.img, x, y, floor_col);
		y++;
	}
}
