/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_helpers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 18:51:38 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/29 07:35:23 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static t_point	*init_horizontal_intersection(t_game *game, int rayId,
				int facing_down, int facing_left)
{
	t_point	*res;
	t_point	inter;
	t_point	step;
	float	tan_angle;

	res = (t_point *)malloc(sizeof(t_point) * 2);
	if (!res)
		return (NULL);
	tan_angle = tanf(game->rays[rayId].angle);
	if (fabsf(game->rays[rayId].angle) < 0.0001f)
		tan_angle = 0.0001f;
	inter.y = floorf(game->map.player.y / TILE) * TILE;
	if (facing_down)
		inter.y += TILE;
	inter.x = game->map.player.x + (inter.y - game->map.player.y) / tan_angle;
	if (facing_down)
		step.y = TILE;
	else
		step.y = -TILE;
	step.x = TILE / tan_angle;
	if ((facing_left && step.x > 0) || (!facing_left && step.x < 0))
		step.x *= -1;
	res[0] = inter;
	res[1] = step;
	return (res);
}

t_hit	horizontal_intersection(t_game *game, int rayId,
			int facing_down, int facing_left)
{
	t_point	*res;
	t_point	inter;
	t_point	step;
	t_hit	hit;

	res = init_horizontal_intersection(game, rayId, facing_down, facing_left);
	inter = res[0];
	step = res[1];
	while (inter.x >= 0 && inter.x < WIDTH
		&& inter.y >= 0 && inter.y < HEIGHT)
	{
		if (check_h_hit(game, facing_down, inter.x, inter.y))
		{
			hit.hit_x = inter.x;
			hit.hit_y = inter.y;
			hit.distance = hypotf(inter.x - game->map.player.x,
					inter.y - game->map.player.y);
			return (free(res), hit);
		}
		inter.x += step.x;
		inter.y += step.y;
	}
	return (free(res), (t_hit){game->map.player.x,
		game->map.player.y, INT_MAX, false, true});
}

static int	check_v_hit(t_game *game, int facing_left, float x, float y)
{
	int	tile_x;
	int	tile_y;

	if (facing_left)
		tile_x = (int)((x - 1) / TILE);
	else
		tile_x = (int)(x / TILE);
	tile_y = (int)(y / TILE);
	if (tile_y >= 0 && tile_y < game->map.height
		&& tile_x >= 0 && tile_x < game->map.width
		&& game->map.map[tile_y][tile_x] == '1')
		return (1);
	return (0);
}

static t_point	*init_vertical_intersection(t_game *game,
				int rayId, int facing_down, int facing_left)
{
	t_point	*res;
	t_point	inter;
	t_point	step;
	float	tan_angle;

	res = malloc(sizeof(t_point) * 2);
	if (!res)
		return (NULL);
	tan_angle = tanf(game->rays[rayId].angle);
	if (fabsf(tan_angle) < 0.0001f)
		tan_angle = 0.0001f;
	inter.x = floorf(game->map.player.x / TILE) * TILE;
	if (!facing_left)
		inter.x += TILE;
	inter.y = game->map.player.y + (inter.x - game->map.player.x) * tan_angle;
	if (facing_left)
		step.x = -TILE;
	else
		step.x = TILE;
	step.y = TILE * tan_angle;
	if ((facing_down && step.y < 0) || (!facing_down && step.y > 0))
		step.y *= -1;
	res[0] = inter;
	res[1] = step;
	return (res);
}

t_hit	vertical_intersection(t_game *game,
			int rayId, int facing_down, int facing_left)
{
	t_point		*res;
	t_point		inter;
	t_point		step;
	t_hit		hit;

	res = init_vertical_intersection(game, rayId, facing_down, facing_left);
	inter = res[0];
	step = res[1];
	while (inter.x >= 0 && inter.x < WIDTH
		&& inter.y >= 0 && inter.y < HEIGHT)
	{
		if (check_v_hit(game, facing_left, inter.x, inter.y))
		{
			hit.hit_x = inter.x;
			hit.hit_y = inter.y;
			hit.distance = hypotf(inter.x - game->map.player.x,
					inter.y - game->map.player.y);
			return (free(res), hit);
		}
		inter.x += step.x;
		inter.y += step.y;
	}
	return (free(res), (t_hit){game->map.player.x,
		game->map.player.y, INT_MAX, true, false});
}
