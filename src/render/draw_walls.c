/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_walls.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 14:43:13 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/27 01:05:26 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static u_int32_t	generate_color(t_game *game, int id, float distance)
{
	float		MAX_DIST;
	uint8_t		alpha;
	uint32_t	color;

	MAX_DIST = 600.0f;
	alpha = fmaxf(100, fminf(255, 255 - (distance / MAX_DIST) * 205));
	if (alpha < 50)
		alpha = 50;
	if (game->rays[id].hit.is_horizontal)
		color = (0x4E6688 << 8) | alpha;
	else
		color = (0x3A4B6A << 8) | alpha;
	return (color);
}

static void	draw_column(t_game *game, float wall_height,
		float distance, int id)
{
	int		start;
	int		end;
	int		y;
	uint32_t color;


	if (wall_height > HEIGHT)
		wall_height = HEIGHT;

	start = (int)((HEIGHT / 2) - (wall_height / 2));
	end = (int)(start + wall_height);

	if (start < 0)
		start = 0;
	if (end > HEIGHT)
		end = HEIGHT;
	color = generate_color(game, id, distance);
	for (y = start; y < end; y++)
	{
		mlx_put_pixel(game->img, id, y, color);
	}
}

void	render_walls(t_game *game)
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
		draw_column(game, wall_height, corrected_dist, i);
		i++;
	}
}
