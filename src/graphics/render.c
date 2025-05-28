/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 21:33:54 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 06:33:42 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	set_background(t_game *game)
{
	int			width;
	int			height;
	int			y;
	int			x;

	width = (int)(WIDTH * SCALE);
	height = (int)(HEIGHT * SCALE);
	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			mlx_put_pixel(game->img, x * SCALE, y * SCALE, 0x222831FF);
			x++;
		}
		y++;
	}
}

static void	draw_2dmap_helper(t_game *game, int map_x,
		int map_y, uint32_t color)
{
	int	px;
	int	py;
	int	dy;
	int	dx;

	dy = 0;
	while (dy < (int)(TILE * SCALE))
	{
		dx = 0;
		while (dx < (int)(TILE * SCALE))
		{
			px = map_x * (int)(TILE * SCALE) + dx;
			py = map_y * (int)(TILE * SCALE) + dy;
			if (dx == 0 || dy == 0)
				mlx_put_pixel(game->img, px, py, 0x000000FF);
			else
				mlx_put_pixel(game->img, px, py, color);
			dx++;
		}
		dy++;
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
