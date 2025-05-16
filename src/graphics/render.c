/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 21:33:54 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/16 18:23:13 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	draw_player(t_game *game)
{
	int			x;
	int			y;
	mlx_image_t	*player_img;
	uint32_t	green;
	
	green = (83 << 24) | (125 << 16) | (93 << 8) | 255;
	player_img = mlx_new_image(game->mlx, game->map.tile_width / 2, game->map.tile_height / 2);
	if (!player_img)
		return;
	y = 0;
	while (y < game->map.tile_height / 2)
	{
		x = 0;
		while (x < game->map.tile_width / 2)
		{
			mlx_put_pixel(player_img, x, y, green);
			x++;
		}
		y++;
	}
	mlx_image_to_window(game->mlx, player_img, game->map.p_x, game->map.p_y);
	game->p_img = player_img;
}

void	set_background(t_game *game)
{
	int         x;
	int         y;
	uint32_t    color;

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

void	draw_2dMap(t_game *game)
{
	int x, y;
	uint32_t color;

	game->map.tile_width = WIDTH / game->map.width;
	game->map.tile_height = HEIGHT / game->map.height;
	game->map.p_x = game->map.p_x * game->map.tile_width;  
	game->map.p_y = game->map.p_y * game->map.tile_height;  
	for (y = 0; y < game->map.height; y++)
	{
		for (x = 0; x < game->map.width; x++)
		{
			char tile = game->map.lines[y][x];

			if (tile == '1')
				color = 0xFFFFFFFF;
			else
				color = 0x000000FF;
			for (int dy = 0; dy < game->map.tile_height; dy++)
			{
				for (int dx = 0; dx < game->map.tile_width; dx++)
				{
					int px = x * game->map.tile_width + dx;
					int py = y * game->map.tile_height + dy;

					if (dx == 0 || dy == 0)
						mlx_put_pixel(game->img, px, py, 0xDCDCDCFF); // light gray grid
					else
						mlx_put_pixel(game->img, px, py, color);
				}
			}
		}
	}
}
