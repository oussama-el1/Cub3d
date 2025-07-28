/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gun_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/01 10:59:59 by yslami            #+#    #+#             */
/*   Updated: 2025/07/27 23:10:47 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void	handle_held_fire(t_game *game, int *last_frame);
static void	handle_full_shoot(t_game *game, int *last_frame);
static void	handle_idle(t_game *game, int *last_frame);

void	gun_rendering(t_game *game)
{
	static int	last_frame = -1;

	if (mlx_is_mouse_down(game->mlx.mlx_ptr, MLX_MOUSE_BUTTON_LEFT))
	{
		handle_held_fire(game, &last_frame);
		return ;
	}
	if (game->gun.shooting)
	{
		handle_full_shoot(game, &last_frame);
		return ;
	}
	handle_idle(game, &last_frame);
}

static void	handle_held_fire(t_game *game, int *last_frame)
{
	int	fire_frame;

	game->gun.frames[IDLE_FRAME_INDEX]->enabled = false;
	if (game->gun.timer / 5 % 2 == 0)
		fire_frame = 2;
	else
		fire_frame = 3;
	game->gun.timer++;
	if (*last_frame != -1 && *last_frame != fire_frame)
		game->gun.frames[*last_frame]->enabled = false;
	game->gun.frames[fire_frame]->enabled = true;
	*last_frame = fire_frame;
}

static void	handle_full_shoot(t_game *game, int *last_frame)
{
	game->gun.frames[IDLE_FRAME_INDEX]->enabled = false;
	if (game->gun.current >= game->gun.frame_count)
	{
		if (*last_frame != -1)
			game->gun.frames[*last_frame]->enabled = false;
		game->gun.current = 0;
		game->gun.shooting = 0;
		*last_frame = -1;
		return ;
	}
	game->gun.timer++;
	if (game->gun.timer < game->gun.frame_delay)
		return ;
	game->gun.timer = 0;
	if (*last_frame != -1)
		game->gun.frames[*last_frame]->enabled = false;
	game->gun.frames[game->gun.current]->enabled = true;
	*last_frame = game->gun.current;
	game->gun.current++;
}

static void	handle_idle(t_game *game, int *last_frame)
{
	if (*last_frame != -1)
		game->gun.frames[*last_frame]->enabled = false;
	game->gun.frames[IDLE_FRAME_INDEX]->enabled = true;
	*last_frame = IDLE_FRAME_INDEX;
}

void	gun_animation(t_game *data)
{
	static bool	was_mouse_down;

	was_mouse_down = false;
	data->text_info.is_mouse_down = mlx_is_mouse_down(data->mlx.mlx_ptr, \
		MLX_MOUSE_BUTTON_LEFT);
	if (data->text_info.is_mouse_down && !was_mouse_down && !data->gun.shooting)
	{
		data->gun.shooting = true;
		data->gun.current = 0;
		data->gun.timer = 0;
	}
	was_mouse_down = data->text_info.is_mouse_down;
	gun_rendering(data);
}
