/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_walls.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 14:43:13 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/25 22:58:12 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void draw_column(t_game *game, float wall_height, int id)
{
	int		x = id;
	int		start;
	int		end;
	int		y;

	if (wall_height > HEIGHT)
		wall_height = HEIGHT;

	start = (int)((HEIGHT / 2) - (wall_height / 2));
	end = (int)(start + wall_height);

	if (start < 0)
		start = 0;
	if (end > HEIGHT)
		end = HEIGHT;

	uint32_t color = 0x4E6688FF;

	for (y = start; y < end; y++)
	{
		mlx_put_pixel(game->img, x, y, color);
	}
}


void render_walls(t_game *game)
{
	t_ray	ray;
	float	d_projection;
	float	wall_height;
	float	corrected_dist;
	int		i = 0;

	d_projection = (WIDTH / 2.0f) / tanf(FOV / 2.0f);

	while (i < NUM_RAYS)
	{
		ray = game->rays[i];
		corrected_dist = ray.hit.distance * cosf(ray.angle - game->map.player.a);
		wall_height = (TILE / corrected_dist) * d_projection;
		draw_column(game, wall_height, i);
		i++;
	}
}
