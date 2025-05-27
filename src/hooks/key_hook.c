/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 11:47:02 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/27 01:30:35 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	clear_image(t_game *game, uint32_t color)
{
	uint32_t x, y;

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
	int	px;
	int	py;
	int	i;
	int	j;

	i = 0;
	while (i < PLAYER_SIZE / 2)
	{
		j = 0;
		while (j < PLAYER_SIZE / 2)
		{
			px = (int)(x + j) / TILE;
			py = (int)(y + i) / TILE;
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

static void	check_key_move(t_game *game, mlx_key_data_t keydata,
			float *next_x, float *next_y)
{
	if (keydata.key == MLX_KEY_W)
	{
		*next_x += game->map.player.dx;
		*next_y += game->map.player.dy;
	}
	else if (keydata.key == MLX_KEY_S)
	{
		*next_x -= game->map.player.dx;
		*next_y -= game->map.player.dy;
	}
	else if (keydata.key == MLX_KEY_D)
	{
		*next_x -= game->map.player.dy;
		*next_y += game->map.player.dx;
	}
	else if (keydata.key == MLX_KEY_A)
	{
		*next_x += game->map.player.dy;
		*next_y -= game->map.player.dx;
	}
}

void	check_key(t_game *game, mlx_key_data_t keydata,
			float *next_x, float *next_y)
{
	if (keydata.key == MLX_KEY_LEFT)
	{
		game->map.player.a -= ROTATION_SPEED;
		if (game->map.player.a < 0)
			game->map.player.a += 2 * PI;
	}
	else if (keydata.key == MLX_KEY_RIGHT)
	{
		game->map.player.a += ROTATION_SPEED;
		if (game->map.player.a > 2 * PI)
			game->map.player.a -= 2 * PI;
	}
	game->map.player.dx = cosf(game->map.player.a) * MOVE_SPEED;
	game->map.player.dy = sinf(game->map.player.a) * MOVE_SPEED;
	check_key_move(game, keydata, next_x, next_y);
}

void	key_hook(mlx_key_data_t keydata, void *param)
{
	t_game	*game;
	float	next_x;
	float	next_y;

	game = (t_game *)param;
	next_x = game->map.player.x;
	next_y = game->map.player.y;
	if (keydata.action != MLX_PRESS && keydata.action != MLX_REPEAT)
		return ;
	else if (keydata.key == MLX_KEY_ESCAPE)
		mlx_close_window(game->mlx);
	check_key(game, keydata, &next_x, &next_y);
	if (keydata.key == MLX_KEY_W || keydata.key == MLX_KEY_A
		|| keydata.key == MLX_KEY_S || keydata.key == MLX_KEY_D)
	{
		if (is_walkable(game, next_x, next_y))
		{
			game->map.player.x = next_x;
			game->map.player.y = next_y;
		}
	}
	clear_image(game, 0x222831FF);
	mini_map(game);
	cast_rays(game);
	render_walls(game);
}
