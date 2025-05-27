/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 21:33:54 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/27 01:23:29 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	set_background(t_game *game)
{
	int width = (int)(WIDTH * SCALE);
	int height = (int)(HEIGHT * SCALE);
	uint32_t color = 0x27548AFF;

	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
			mlx_put_pixel(game->img, x * SCALE, y * SCALE, color);
	}
}

static void	draw_2dmap_helper(t_game *game, int map_x,
		int map_y, uint32_t color)
{
	int	px, py;
	int	tile_scaled = (int)(TILE * SCALE);

	for (int dy = 0; dy < tile_scaled; dy++)
	{
		for (int dx = 0; dx < tile_scaled; dx++)
		{
			px = map_x * tile_scaled + dx;
			py = map_y * tile_scaled + dy;

			if (dx == 0 || dy == 0)
				mlx_put_pixel(game->img, px, py, 0x000000FF);
			else
				mlx_put_pixel(game->img, px, py, color);
		}
	}
}

void	draw_2dmap(t_game *game)
{
	int			x;
	int			y;
	int32_t		color;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.map[y][x] == '1')
				color = 0x000000FF;
			else if (game->map.map[y][x] == ' ')
				color = 0xFFFFFF00;
			else
				color = 0xFFFFFFFF;
			draw_2dmap_helper(game, x, y, color);
			x++;
		}
		y++;
	}
}
