/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_helpers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 18:51:38 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/27 20:15:37 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	normalize_angle(t_ray *ray)
{
	ray->angle = fmodf(ray->angle, 2 * PI);
	if (ray->angle < 0)
		ray->angle += 2 * PI;
}

void	render_ray(t_game *game, int ray_id)
{
	t_ray *ray = &game->rays[ray_id];

	float start_x = (game->map.player.x + PLAYER_SIZE / 2.0f) * SCALE;
	float start_y = (game->map.player.y + PLAYER_SIZE / 2.0f) * SCALE;
	float end_x = ray->hit.hit_x * SCALE;
	float end_y = ray->hit.hit_y * SCALE;

	float dx = end_x - start_x;
	float dy = end_y - start_y;
	int steps = (int)fmaxf(fabsf(dx), fabsf(dy));
	if (steps == 0) steps = 1;

	float x_inc = dx / steps;
	float y_inc = dy / steps;
	float x = start_x;
	float y = start_y;

	for (int i = 0; i <= steps; i++)
	{
		int px = (int)x;
		int py = (int)y;
		if (px >= 0 && px < WIDTH * SCALE && py >= 0 && py < HEIGHT * SCALE)
			mlx_put_pixel(game->img, px, py, 0x8E1616FF);
		x += x_inc;
		y += y_inc;
	}
}
