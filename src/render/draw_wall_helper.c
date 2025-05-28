/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 00:22:33 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 22:31:07 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static uint32_t	get_color(int r, int g, int b, int alpha)
{
	return (r << 24 | g << 16 | b << 8 | alpha);
}

static void	draw_ceiling(t_game *game, int start, int x)
{
	int			y;
	uint32_t	color;

	color = get_color(
			game->config.ceiling_color.r,
			game->config.ceiling_color.g,
			game->config.ceiling_color.b, 255);
	y = 0;
	while (y < start)
	{
		mlx_put_pixel(game->img, x, y, color);
		y++;
	}
}

static void	draw_floor(t_game *game, int start, int x)
{
	uint32_t	color;

	color = get_color(
			game->config.floor_color.r,
			game->config.floor_color.g,
			game->config.floor_color.b, 255);
	while (start < HEIGHT)
	{
		mlx_put_pixel(game->img, x, start, color);
		start++;
	}
}

static u_int32_t	generate_color(t_game *game, int id, float distance)
{
	float		max_dist;
	uint8_t		alpha;
	uint32_t	color;

	max_dist = 600.0f;
	alpha = fmaxf(100, fminf(255, 255 - (distance / max_dist) * 205));
	if (alpha < 50)
		alpha = 50;
	if (game->rays[id].hit.is_horizontal)
		color = (0x3A4B6A << 8) | alpha;
	else
		color = (0x4E6688 << 8) | alpha;
	return (color);
}

static mlx_texture_t	*get_wall_texture(t_game *game, t_ray *ray)
{
	if (ray->wall_dir == NORTH)
		return (game->config.n_texture_ptr);
	if (ray->wall_dir == SOUTH)
		return (game->config.s_texture_ptr);
	if (ray->wall_dir == EAST)
		return (game->config.e_texture_ptr);
	return (game->config.w_texture_ptr);
}

void	draw_column(t_game *game, float wall_height, int id)
{
	mlx_texture_t	*tex;
	uint32_t		color;
	int				start;
	int				end;

	if (wall_height > HEIGHT)
		wall_height = HEIGHT;
	start = (HEIGHT / 2) - (wall_height / 2);
	end = (HEIGHT / 2) + (wall_height / 2);
	draw_ceiling(game, start, id);
	draw_floor(game, end, id);

	tex = get_wall_texture(game, &game->rays[id]);
}
