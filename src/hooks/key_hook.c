/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 11:47:02 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/30 09:33:45 by oel-hadr         ###   ########.fr       */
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

static void	check_key(t_game *game, int *move,
			float *next_x, float *next_y)
{
	if (mlx_is_key_down(game->mlx, MLX_KEY_LEFT))
	{
		game->map.player.a -= ROTATION_SPEED;
		if (game->map.player.a < 0)
			game->map.player.a += 2 * PI;
		*move = 1;
	}
	else if (mlx_is_key_down(game->mlx, MLX_KEY_RIGHT))
	{
		game->map.player.a += ROTATION_SPEED;
		if (game->map.player.a > 2 * PI)
			game->map.player.a -= 2 * PI;
		*move = 1;
	}
	game->map.player.dx = cosf(game->map.player.a) * MOVE_SPEED;
	game->map.player.dy = sinf(game->map.player.a) * MOVE_SPEED;
	check_key_move(game, next_x, next_y);
}

static bool	check_bounds(t_game *game, float x, float y)
{
	x = (int)(x / TILE);
	y = (int)(y / TILE);
	if (x < 0 || x >= game->map.width || y < 0 || y >= game->map.height)
		return (false);
	return (true);
}

void	key_hook(void *param)
{
	t_game	*game;
	float	next_x;
	float	next_y;
	int		move;

	move = 0;
	game = (t_game *)param;
	next_x = game->map.player.x;
	next_y = game->map.player.y;
	if (mlx_is_key_down(game->mlx, MLX_KEY_ESCAPE))
	{
		mlx_close_window(game->mlx);
		return ;
	}
	check_key(game, &move, &next_x, &next_y);
	if (next_x != game->map.player.x
		|| next_y != game->map.player.y)
	{
		if (check_bounds(game, next_x, game->map.player.y) && game->map.map
			[(int)(game->map.player.y / TILE)][(int)(next_x / TILE)] != '1')
		{
			game->map.player.x = next_x;
			move = 1;
		}
		if (check_bounds(game, game->map.player.x, next_y) && game->map.map
			[(int)(next_y / TILE)][(int)(game->map.player.x / TILE)] != '1')
		{
			game->map.player.y = next_y;
			move = 1;
		}
	}
	if (move)
		render_graphics(game);
}
