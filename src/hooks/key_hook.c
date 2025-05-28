/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 11:47:02 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 06:36:46 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	clear_image(t_game *game, uint32_t color)
{
	uint32_t	x;
	uint32_t	y;

	y = 0;
	while (y < game->img->height)
	{
		x = 0;
		while (x < game->img->width)
		{
			mlx_put_pixel(game->img, x, y, color);
			x++;
		}
		y++;
	}
}

bool	is_walkable(t_game *game, float x, float y)
{
	int		map_x;
	int		map_y;
	float	check_x;
	float	check_y;

	check_x = x - PLAYER_SIZE / 2;
	while (check_x <= x + PLAYER_SIZE / 2)
	{
		check_y = y - PLAYER_SIZE / 2;
		while (check_y <= y + PLAYER_SIZE / 2)
		{
			if ((check_x - x) * (check_x - x) + (check_y - y)
				* (check_y - y) <= PLAYER_SIZE / 2 * PLAYER_SIZE / 2)
			{
				map_x = (int)(check_x / TILE);
				map_y = (int)(check_y / TILE);
				if (map_x < 0 || map_x >= game->map.width
					|| map_y < 0 || map_y >= game->map.height
					|| game->map.map[map_y][map_x] == '1')
					return (false);
			}
			check_y++;
		}
		check_x++;
	}
	return (true);
}

static void	check_key_move(t_game *game,
			float *next_x, float *next_y)
{
	if (mlx_is_key_down(game->mlx, MLX_KEY_W))
	{
		*next_x += game->map.player.dx;
		*next_y += game->map.player.dy;
	}
	else if (mlx_is_key_down(game->mlx, MLX_KEY_S))
	{
		*next_x -= game->map.player.dx;
		*next_y -= game->map.player.dy;
	}
	else if (mlx_is_key_down(game->mlx, MLX_KEY_D))
	{
		*next_x -= game->map.player.dy;
		*next_y += game->map.player.dx;
	}
	else if (mlx_is_key_down(game->mlx, MLX_KEY_A))
	{
		*next_x += game->map.player.dy;
		*next_y -= game->map.player.dx;
	}
}

void	check_key(t_game *game,
			float *next_x, float *next_y)
{
	if (mlx_is_key_down(game->mlx, MLX_KEY_LEFT))
	{
		game->map.player.a -= ROTATION_SPEED;
		if (game->map.player.a < 0)
			game->map.player.a += 2 * PI;
	}
	else if (mlx_is_key_down(game->mlx, MLX_KEY_RIGHT))
	{
		game->map.player.a += ROTATION_SPEED;
		if (game->map.player.a > 2 * PI)
			game->map.player.a -= 2 * PI;
	}
	game->map.player.dx = cosf(game->map.player.a) * MOVE_SPEED;
	game->map.player.dy = sinf(game->map.player.a) * MOVE_SPEED;
	check_key_move(game, next_x, next_y);
}

void	key_hook(void *param)
{
	t_game	*game;
	float	next_x;
	float	next_y;

	game = (t_game *)param;
	next_x = game->map.player.x;
	next_y = game->map.player.y;
	if (mlx_is_key_down(game->mlx, MLX_KEY_ESCAPE))
	{
		mlx_close_window(game->mlx);
		return ;
	}
	check_key(game, &next_x, &next_y);
	if (next_x != game->map.player.x
		|| next_y != game->map.player.y)
	{
		if (is_walkable(game, next_x, game->map.player.y))
			game->map.player.x = next_x;
		if (is_walkable(game, game->map.player.x, next_y))
			game->map.player.y = next_y;
	}
	clear_image(game, 0x222831FF);
	cast_rays(game);
	render_walls(game);
}
