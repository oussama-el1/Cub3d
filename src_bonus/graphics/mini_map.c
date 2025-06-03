/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/31 10:46:14 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/06/02 10:14:15 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

void	draw_pixel(mlx_image_t *img, int x, int y, uint32_t color)
{
	if (x < 0 || x >= (int)img->width || y < 0 || y >= (int)img->height)
		return ;
	mlx_put_pixel(img, x, y, color);
}

static void	draw_player(t_game *game)
{
	int	dx;
	int	dy;

	dy = -2;
	while (dy <= 2)
	{
		dx = -2;
		while (dx <= 2)
		{
			draw_pixel(game->text_info.map,
				dx + MMAP_RADIUS, dy + MMAP_RADIUS, 0xFF0000FF);
			dx++;
		}
		dy++;
	}
	draw_fov(game);
}

static uint32_t	get_tile_color(t_game *g, int map_x, int map_y)
{
	if (map_y >= 0 && map_y < g->map.height
		&& map_x >= 0 && map_x < g->map.width)
	{
		if (g->map.map[map_y][map_x] == '1')
			return (0x2A629AFF);
		else if (g->map.map[map_y][map_x] == '2')
			return (0x9FC87EFF);
		else
			return (0xC4E1E6FF);
	}
	return (0x254D70FF);
}

static void	draw_minimap_pixel(t_game *g, int x, int y)
{
	int		dx;
	int		dy;
	int		map_x;
	int		map_y;

	dx = x - MMAP_RADIUS;
	dy = y - MMAP_RADIUS;
	if (dx * dx + dy * dy > MMAP_RADIUS * MMAP_RADIUS)
		return ;
	map_x = floor(g->pl.pos.y + dx / (double)TILE_MMAP);
	map_y = floor(g->pl.pos.x + dy / (double)TILE_MMAP);
	draw_pixel(g->text_info.map, x, y, get_tile_color(g, map_x, map_y));
}

void	mini_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < MMAP_RADIUS * 2)
	{
		x = 0;
		while (x < MMAP_RADIUS * 2)
		{
			draw_minimap_pixel(game, x, y);
			x++;
		}
		y++;
	}
	draw_player(game);
}
