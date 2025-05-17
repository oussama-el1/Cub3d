/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 11:47:02 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/17 18:48:37 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

bool	is_walkable(t_game *game, float x, float y)
{
	int	px, py;
	int	tile_w = game->map.tile_width;
	int	tile_h = game->map.tile_height;
	int	player_w = tile_w / 2;
	int	player_h = tile_h / 2;

	for (int i = 0; i < player_h; i++)
	{
		for (int j = 0; j < player_w; j++)
		{
			px = (int)(x + j) / tile_w;
			py = (int)(y + i) / tile_h;

			if (px < 0 || px >= game->map.width || py < 0 || py >= game->map.height)
				return (false);

			if (game->map.lines[py][px] == '1')
				return (false);
		}
	}
	return (true);
}

void	check_key(t_game *game, mlx_key_data_t keydata, float *next_x, float *next_y)
{
	if (keydata.key == MLX_KEY_ESCAPE)
		mlx_close_window(game->mlx);
	else if (keydata.key == MLX_KEY_UP)
	{
		*next_x += game->map.p_dx;
		*next_y += game->map.p_dy;
	}
	else if (keydata.key == MLX_KEY_DOWN)
	{
		*next_x -= game->map.p_dx;
		*next_y -= game->map.p_dy;
	}
	else if (keydata.key == MLX_KEY_LEFT)
	{
		game->map.p_a -= 0.1;
		if (game->map.p_a < 0)
			game->map.p_a += 2 * PI;
	}
	else if (keydata.key == MLX_KEY_RIGHT)
	{
		game->map.p_a += 0.1;
		if (game->map.p_a > 2 * PI)
			game->map.p_a -= 2 * PI;
	}
}

void	key_hook(mlx_key_data_t keydata, void *param)
{
	float	next_x;
	float	next_y;
	t_game	*game;
	if (keydata.action != MLX_PRESS && keydata.action != MLX_REPEAT)
		return;
	game = (t_game *)param;
	next_x = game->map.p_x;
	next_y = game->map.p_y;
	check_key(game, keydata, &next_x, &next_y);
	game->map.p_dx = cosf(game->map.p_a) * 5;
	game->map.p_dy = sinf(game->map.p_a) * 5;
	if (keydata.key == MLX_KEY_UP || keydata.key == MLX_KEY_DOWN)
	{
		if (is_walkable(game, next_x, next_y))
		{
			game->map.p_x = next_x;
			game->map.p_y = next_y;
		}
	}
	if (game->p_img)
		mlx_delete_image(game->mlx, game->p_img);
	draw_player(game);
}
