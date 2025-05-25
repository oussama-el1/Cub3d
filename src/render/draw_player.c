/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 18:33:25 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/25 19:08:10 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

// static void	draw_thick_pixel(t_game *game, int x, int y)
// {
// 	int	ox;
// 	int	oy;
// 	int	px;
// 	int	py;

// 	ox = -1;
// 	while (ox <= 1)
// 	{
// 		oy = -1;
// 		while (oy <= 1)
// 		{
// 			px = x + ox;
// 			py = y + oy;
// 			if (px >= 0 && px < TILE / 2 && py >= 0 && py < TILE / 2)
// 				mlx_put_pixel(game->p_img, px, py, (uint32_t)0xFF9F00FF);
// 			oy++;
// 		}
// 		ox++;
// 	}
// }

// static void	draw_direction_line(t_game *game, t_line *line)
// {
// 	int	i;

// 	i = 0;
// 	while (i < line->steps)
// 	{
// 		draw_thick_pixel(game, (int)line->x, (int)line->y);
// 		line->x += line->x_inc;
// 		line->y += line->y_inc;
// 		i++;
// 	}
// }

// static void	draw_direction(t_game *game)
// {
// 	t_line	line;
// 	int		cx;
// 	int		cy;
// 	float	end_x;
// 	float	end_y;

// 	cx = PLAYER_SIZE / 2;
// 	cy = PLAYER_SIZE / 2;
// 	end_x = cx + cosf(game->map.player.a) * cx;
// 	end_y = cy + sinf(game->map.player.a) * cy;
// 	line.x = cx;
// 	line.y = cy;
// 	line.x_inc = (end_x - cx) / fmaxf(fabsf(end_x - cx), fabsf(end_y - cy));
// 	line.y_inc = (end_y - cy) / fmaxf(fabsf(end_x - cx), fabsf(end_y - cy));
// 	line.steps = (int)fmaxf(fabsf(end_x - cx), fabsf(end_y - cy));
// 	draw_direction_line(game, &line);
// }

void	draw_player(t_game *game)
{
	int		radius = (int)(PLAYER_SIZE / 2 * SCALE);
	int		cx = (int)((game->map.player.x + PLAYER_SIZE / 2) * SCALE);
	int		cy = (int)((game->map.player.y + PLAYER_SIZE / 2) * SCALE);
	int		x_start = (int)(game->map.player.x * SCALE);
	int		y_start = (int)(game->map.player.y * SCALE);
	int		x_end = x_start + (int)(PLAYER_SIZE * SCALE);
	int		y_end = y_start + (int)(PLAYER_SIZE * SCALE);

	for (int y = y_start; y < y_end; y++)
	{
		for (int x = x_start; x < x_end; x++)
		{
			int dx = x - cx;
			int dy = y - cy;
			if (dx * dx + dy * dy <= radius * radius)
				mlx_put_pixel(game->img, x, y, 0xFF0000FF);
		}
	}
}
