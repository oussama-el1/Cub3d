/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 00:40:55 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/29 07:31:50 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	check_h_hit(t_game *game, int facing_down, int x, int y)
{
	int		tile_x;
	int		tile_y;

	tile_x = (int)(x / TILE);
	if (!facing_down)
		tile_y = (int)((y - 1) / TILE);
	else
		tile_y = (int)((y) / TILE);
	if (tile_y >= 0 && tile_y < game->map.height
		&& tile_x >= 0 && tile_x < game->map.width
		&& game->map.map[tile_y][tile_x] == '1')
		return (1);
	return (0);
}

static void	normalize_angle(t_ray *ray)
{
	ray->angle = fmodf(ray->angle, 2 * PI);
	if (ray->angle < 0)
		ray->angle += 2 * PI;
}

static void	set_hit(t_ray *ray, t_hit *hit_v, int vertical)
{
	int		facing_down;
	int		facing_left;

	facing_down = ray->angle > 0 && ray->angle < PI;
	facing_left = ray->angle > 0.5f * PI && ray->angle < 1.5f * PI;
	hit_v->is_vertical = vertical;
	hit_v->is_horizontal = !vertical;
	ray->hit = *hit_v;
	if (vertical)
	{
		if (facing_left)
			ray->wall_dir = EAST;
		else
			ray->wall_dir = WEST;
	}
	else
	{
		if (facing_down)
			ray->wall_dir = NORTH;
		else
			ray->wall_dir = SOUTH;
	}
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
		set_hit(ray, &hit_v, true);
	else
		set_hit(ray, &hit_h, false);
}

void	cast_rays(t_game *game)
{
	int		i;
	float	r_angle;

	i = 0;
	r_angle = game->map.player.a - (FOV / 2);
	while (i < NUM_RAYS)
	{
		game->rays[i].id = i;
		game->rays[i].angle = r_angle;
		normalize_angle(&game->rays[i]);
		cast_ray(game, &game->rays[i]);
		r_angle += FOV / NUM_RAYS;
		i++;
	}
}
