/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 11:47:02 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/21 17:38:59 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

bool	is_walkable(t_game *game, float x, float y)
{
	int	px;
	int	py;
	int	i;
	int	j;

	i = 0;
	while (i < game->map.tile_height / 2)
	{
		j = 0;
		while (j < game->map.tile_width / 2)
		{
			px = (int)(x + j) / game->map.tile_width;
			py = (int)(y + i) / game->map.tile_height;
			if (px < 0 || px >= game->map.width
				|| py < 0 || py >= game->map.height)
				return (false);
			if (game->map.map[py][px] == '1')
				return (false);
			j++;
		}
		i++;
	}
	return (true);
}

void	check_key(t_game *game, mlx_key_data_t keydata,
			float *next_x, float *next_y)
{
	if (keydata.key == MLX_KEY_ESCAPE)
		mlx_close_window(game->mlx);
	else if (keydata.key == MLX_KEY_UP)
	{
		*next_x += game->map.player.dx;
		*next_y += game->map.player.dy;
	}
	else if (keydata.key == MLX_KEY_DOWN)
	{
		*next_x -= game->map.player.dx;
		*next_y -= game->map.player.dy;
	}
	else if (keydata.key == MLX_KEY_LEFT)
	{
		game->map.player.a -= 0.1;
		if (game->map.player.a < 0)
			game->map.player.a += 2 * PI;
	}
	else if (keydata.key == MLX_KEY_RIGHT)
	{
		game->map.player.a += 0.1;
		if (game->map.player.a > 2 * PI)
			game->map.player.a -= 2 * PI;
	}
}

void	key_hook(mlx_key_data_t keydata, void *param)
{
	float	next_x;
	float	next_y;
	t_game	*game;

	if (keydata.action != MLX_PRESS && keydata.action != MLX_REPEAT)
		return ;
	game = (t_game *)param;
	next_x = game->map.player.x;
	next_y = game->map.player.y;
	check_key(game, keydata, &next_x, &next_y);
	game->map.player.dx = cosf(game->map.player.a) * 5;
	game->map.player.dy = sinf(game->map.player.a) * 5;
	if (keydata.key == MLX_KEY_UP || keydata.key == MLX_KEY_DOWN)
	{
		if (is_walkable(game, next_x, next_y))
		{
			game->map.player.x = next_x;
			game->map.player.y = next_y;
		}
	}
	if (game->p_img)
		mlx_delete_image(game->mlx, game->p_img);
	draw_player(game);
}
