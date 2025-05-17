/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 21:33:54 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/17 18:33:41 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	set_background(t_game *game)
{
	int			x;
	int			y;
	uint32_t	color;

	x = 0;
	y = 0;
	color = (220 << 24) | (220 << 16) | (220 << 8) | 255;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			mlx_put_pixel(game->img, x, y, color);
			x++;
		}
		y++;
	}
}

static void	draw_2dMap_helper(t_game *game, int x, int y, uint32_t color)
{
	int	dx;
	int	dy;
	int	px;
	int	py;

	dy = 0;
	while (dy < game->map.tile_height)
	{
		dx = 0;
		while (dx < game->map.tile_width)
		{
			px = x * game->map.tile_width + dx;
			py = y * game->map.tile_height + dy;
			if (dx == 0 || dy == 0)
				mlx_put_pixel(game->img, px, py, 0xDCDCDCFF);
			else
				mlx_put_pixel(game->img, px, py, color);
			dx++;
		}
		dy++;
	}
}

void	draw_2dMap(t_game *game)
{
	int			x;
	int			y;
	int32_t		color;

	game->map.tile_width = WIDTH / game->map.width;
	game->map.tile_height = HEIGHT / game->map.height;
	game->map.p_x = game->map.p_x * game->map.tile_width;
	game->map.p_y = game->map.p_y * game->map.tile_height;
	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.lines[y][x] == '1')
				color = 0xFFFFFFFF;
			else
				color = 0x000000FF;
			draw_2dMap_helper(game, x, y, color);
			x++;
		}
		y++;
	}
}
