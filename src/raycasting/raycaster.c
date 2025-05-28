/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 00:40:55 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 05:13:40 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

t_hit horizontal_intersection(t_game *game, int rayId, int facing_down, int facing_left)
{
	t_hit hit;
	float x, y, x_step, y_step;
	float ray_angle = game->rays[rayId].angle;
	float tan_angle = tanf(ray_angle);
	if (fabsf(tan_angle) < 0.0001f)
		tan_angle = 0.0001f;

	y = floorf(game->map.player.y / TILE) * TILE;
	if (facing_down)
		y += TILE;
	x = game->map.player.x + (y - game->map.player.y) / tan_angle;

	y_step = TILE * (facing_down ? 1 : -1);
	x_step = TILE / tan_angle;
	if ((facing_left && x_step > 0) || (!facing_left && x_step < 0))
		x_step *= -1;

	while (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
	{
		int tile_x = (int)(x / TILE);
		int tile_y = (int)((y - (facing_down ? 0 : 1)) / TILE);

		if (tile_y >= 0 && tile_y < game->map.height &&
			tile_x >= 0 && tile_x < game->map.width &&
			game->map.map[tile_y][tile_x] == '1')
		{
			hit.hit_x = x;
			hit.hit_y = y;
			hit.distance = hypotf(x - game->map.player.x, y - game->map.player.y);
			return hit;
		}
		x += x_step;
		y += y_step;
	}
	hit.hit_x = game->map.player.x;
	hit.hit_y = game->map.player.y;
	hit.distance = INT_MAX;
	return hit;
}

t_hit vertical_intersection(t_game *game, int rayId, int facing_down, int facing_left)
{
	t_hit hit;
	float x, y, x_step, y_step;
	float ray_angle = game->rays[rayId].angle;
	float tan_angle = tanf(ray_angle);
	if (fabsf(tan_angle) < 0.0001f)
		tan_angle = 0.0001f;

	x = floorf(game->map.player.x / TILE) * TILE;
	if (!facing_left)
		x += TILE;
	y = game->map.player.y + (x - game->map.player.x) * tan_angle;

	x_step = TILE * (facing_left ? -1 : 1);
	y_step = TILE * tan_angle;
	if ((facing_down && y_step < 0) || (!facing_down && y_step > 0))
		y_step *= -1;

	while (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
	{
		int tile_x = (int)((x - (facing_left ? 1 : 0)) / TILE);
		int tile_y = (int)(y / TILE);

		if (tile_y >= 0 && tile_y < game->map.height &&
			tile_x >= 0 && tile_x < game->map.width &&
			game->map.map[tile_y][tile_x] == '1')
		{
			hit.hit_x = x;
			hit.hit_y = y;
			hit.distance = hypotf(x - game->map.player.x, y - game->map.player.y);
			return hit;
		}
		x += x_step;
		y += y_step;
	}
	hit.hit_x = game->map.player.x;
	hit.hit_y = game->map.player.y;
	hit.distance = INT_MAX;
	return hit;
}

static void	cast_ray(t_game *game, t_ray *ray)
{
	int		facing_down;
	int		facing_left;
	t_hit	hit_h;
	t_hit	hit_v;

	facing_down = ray->angle > 0 && ray->angle < PI;
	facing_left = ray->angle > 0.5f * PI && ray->angle < 1.5f * PI;
	hit_h = horizontal_intersection(game,
				ray->id, facing_down, facing_left);
	hit_v = vertical_intersection(game,
				ray->id, facing_down, facing_left);
	if (hit_v.distance < hit_h.distance)
	{
		hit_v.is_vertical = true;
		hit_v.is_horizontal = false;
		ray->hit = hit_v;
		ray->wall_dir = facing_left ? EAST : WEST;
	}
	else
	{
		hit_h.is_vertical = false;
		hit_h.is_horizontal = true;
		ray->hit = hit_h;
		ray->wall_dir = facing_down ? NORTH : SOUTH;
	}
}

void	cast_rays(t_game *game)
{
	int i;
	float r_angle;
	
	i = 0;
	r_angle = game->map.player.a - (FOV / 2);
	while (i < NUM_RAYS)
	{
		game->rays[i].id = i;
		game->rays[i].angle = r_angle;
		normalize_angle(&game->rays[i]);
		cast_ray(game, &game->rays[i]);
		// render_ray(game, i);
		r_angle += FOV / NUM_RAYS; 
		i++;
	}
}
