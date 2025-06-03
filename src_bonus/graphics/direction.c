/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   direction.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/01 14:33:48 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/06/01 14:34:54 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void	draw_ray(t_game *g, int ray, double start_angle, double end_angle)
{
	int		i;
	int		dx;
	int		dy;
	double	ray_angle;

	ray_angle = start_angle + (ray / 30.0) * (end_angle - start_angle);
	i = 1;
	while (i <= 15)
	{
		dx = MMAP_RADIUS + (int)(cos(ray_angle) * i);
		dy = MMAP_RADIUS + (int)(sin(ray_angle) * i);
		draw_pixel(g->text_info.map, dx, dy, 0xFFFF00FF);
		i++;
	}
}

void	draw_fov(t_game *g)
{
	double	angle;
	double	start_angle;
	double	end_angle;
	int		ray;

	angle = atan2(g->pl.dir.x, g->pl.dir.y);
	start_angle = angle - (30.0 * M_PI / 180.0);
	end_angle = angle + (30.0 * M_PI / 180.0);
	ray = 0;
	while (ray <= 30)
	{
		draw_ray(g, ray, start_angle, end_angle);
		ray++;
	}
}
