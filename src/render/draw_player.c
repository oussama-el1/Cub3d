/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 18:33:25 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 06:40:13 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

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
