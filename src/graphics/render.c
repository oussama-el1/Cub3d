/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 21:33:54 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/17 16:15:57 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void draw_player(t_game *game)
{
	int			x, y;
	uint32_t	green = (83 << 24) | (125 << 16) | (93 << 8) | 255;
	uint32_t	red = 0xFF0000FF;
	int			size = game->map.tile_width / 2;

	mlx_image_t *player = mlx_new_image(game->mlx, size, size);
	if (!player)
		return;

	for (y = 0; y < size; y++)
	{
		for (x = 0; x < size; x++)
			mlx_put_pixel(player, x, y, green);
	}

	int center_x = size / 2;
	int center_y = size / 2;
	int dir_length = size / 2;

	float end_x = center_x + cosf(game->map.p_a) * dir_length;
	float end_y = center_y + sinf(game->map.p_a) * dir_length;

	float dx = end_x - center_x;
	float dy = end_y - center_y;
	float steps = fmaxf(fabsf(dx), fabsf(dy));
	float x_inc = dx / steps;
	float y_inc = dy / steps;
	float x_pos = center_x;
	float y_pos = center_y;

	for (int i = 0; i < steps; i++)
	{
		for (int ox = -1; ox <= 1; ox++)
		{
			for (int oy = -1; oy <= 1; oy++)
			{
				int px = (int)x_pos + ox;
				int py = (int)y_pos + oy;
				if (px >= 0 && px < size && py >= 0 && py < size)
					mlx_put_pixel(player, px, py, red);
			}
		}
		x_pos += x_inc;
		y_pos += y_inc;
	}

	game->p_img = player;
	mlx_image_to_window(game->mlx, game->p_img, game->map.p_x, game->map.p_y);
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
