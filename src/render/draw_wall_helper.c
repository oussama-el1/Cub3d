/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 00:22:33 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/29 06:27:23 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static void	draw_ceiling(t_game *game, int end, int x)
{
	int			y;
	uint32_t	color;

	color = get_color(
			game->config.ceiling_color.r,
			game->config.ceiling_color.g,
			game->config.ceiling_color.b, 255);
	y = 0;
	while (y < end)
	{
		mlx_put_pixel(game->img, x, y, color);
		y++;
	}
}

static void	draw_floor(t_game *game, int start, int x)
{
	uint32_t	color;
	int			y;

	color = get_color(
			game->config.floor_color.r,
			game->config.floor_color.g,
			game->config.floor_color.b, 255);
	y = start;
	while (y < HEIGHT)
	{
		mlx_put_pixel(game->img, x, y, color);
		y++;
	}
}

static int	get_x_offset(t_game *game, t_ray ray)
{
	float	hit;
	float	offset_ratio;

	if (ray.hit.is_horizontal)
		hit = ray.hit.hit_x;
	else
		hit = ray.hit.hit_y;
	offset_ratio = fmodf(hit, TILE) / TILE;
	return (offset_ratio * game->textures[ray.wall_dir]->width);
}

static uint32_t	get_ray_pixel(mlx_texture_t *tex, int x_offset,
			int y, int wall_height)
{
	uint8_t	*px;
	int		d_top;
	int		y_offset;
	int		index;

	d_top = y + (wall_height / 2) - (HEIGHT / 2);
	y_offset = (d_top / (float)wall_height) * tex->height;
	if (y_offset >= (int)tex->height)
		y_offset = tex->height - 1;
	index = ((y_offset * tex->width) + x_offset) * tex->bytes_per_pixel;
	px = &tex->pixels[index];
	return (get_color(px[0], px[1], px[2], 0));
}

void	draw_column(t_game *game, int wall_height, int id)
{
	int				start;
	int				end;
	int				x_offset;
	mlx_texture_t	*tex;

	start = (HEIGHT / 2) - (wall_height / 2);
	if (start < 0)
		start = 0;
	end = (HEIGHT / 2) + (wall_height / 2);
	if (end > HEIGHT)
		end = HEIGHT;
	draw_ceiling(game, start, id);
	draw_floor(game, end, id);
	tex = game->textures[game->rays[id].wall_dir];
	x_offset = get_x_offset(game, game->rays[id]);
	if (x_offset >= (int)tex->width)
		x_offset = tex->width - 1;
	while (start < end)
	{
		mlx_put_pixel(game->img, id, start,
			get_ray_pixel(tex, x_offset, start, wall_height)
			| get_alpha(game, id));
		start++;
	}
}
