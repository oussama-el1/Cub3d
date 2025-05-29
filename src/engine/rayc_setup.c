/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rayc_setup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 18:37:45 by yslami            #+#    #+#             */
/*   Updated: 2025/05/29 22:20:35 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_limits(t_game *data, int x);
static void	hitted_side(t_game *data);
static void	draw_text0(t_game *data);

// static uint8_t    get_alpha(t_game *game)
// {
//     uint8_t    alpha;

//     alpha = fmaxf(100, fminf(255, 255
//                 - (game->dda.perp_wall_dist * 100000) * 205));
//     if (alpha < 50)
//         alpha = 50;
//     return (alpha);
// }

// static uint8_t	get_alpha(double dist)
// {
// 	if (dist < 0.0)
// 		dist = 0.0;
// 	if (dist > MAX_DIST)
// 		dist = MAX_DIST;

// 	double t = dist / MAX_DIST;  // normalize distance to [0, 1]
// 	uint8_t alpha = (uint8_t)(MIN_ALPHA + (1.0 - t) * (MAX_ALPHA - MIN_ALPHA));
// 	return alpha;
// }

static uint32_t	get_col(t_game *data, int texx, int texy)
{
	int				index;
	t_color			color;
	mlx_texture_t	*tex = data->texs[data->text_info.side].tex;

	index = (texy * tex->width + texx) * 4;
	color.r = tex->pixels[index + 0];
	color.g = tex->pixels[index + 1];
	color.b = tex->pixels[index + 2];

	return (color.r << 24 | color.g << 16 | color.b << 8 | 0);
}

void	draw_text(t_game *data, int x)
{
	double		step;
	double		texpos;
	int			y;
	uint32_t	color;

	draw_limits(data, x);
	draw_text0(data);
	step = 1.0 * data->text_info.tex_h / data->dda.line_height;
	texpos = (data->dda.draw_start - HEIGHT / 2 + data->dda.line_height / 2) * step;
	y = data->dda.draw_start;
	while (y < data->dda.draw_end + 1)
	{
		data->text_info.tex_y = (int)texpos & (data->text_info.tex_h - 1);
		texpos += step;
		color = get_col(data, data->text_info.text_offset, data->text_info.tex_y);
		mlx_put_pixel(data->mlx.img, x, y, color | 	\
			255);
		y++;
	}
}

static void	draw_text0(t_game *data)
{
	if (data->dda.side == X)
		data->text_info.wall_hit_x = data->pl.pos.y + data->dda.perp_wall_dist \
			* data->dda.rcst.ray.y;
	else
		data->text_info.wall_hit_x = data->pl.pos.x + data->dda.perp_wall_dist \
			* data->dda.rcst.ray.x;
	data->text_info.wall_hit_x -= floor(data->text_info.wall_hit_x);
	hitted_side(data);
	data->text_info.text_offset = (int)(data->text_info.wall_hit_x * \
		(double)data->text_info.tex_w);
	// correction for edge case (the other side)
	if (data->dda.side == X && data->dda.rcst.ray.x > 0)//SO
		data->text_info.text_offset = (double)data->text_info.tex_w - \
			data->text_info.text_offset - 1;
	if (data->dda.side == Y && data->dda.rcst.ray.y < 0)//WE
		data->text_info.text_offset = (double)data->text_info.tex_w - \
			data->text_info.text_offset - 1;
}

static void	hitted_side(t_game *data)
{
	if (data->dda.side == X && data->dda.rcst.ray.x > 0)
	{
		data->text_info.tex_h = data->texs[SO].tex->height;
		data->text_info.tex_w = data->texs[SO].tex->width;
		data->text_info.side = SO;
	}
	else if (data->dda.side == X && data->dda.rcst.ray.x < 0)
	{
		data->text_info.tex_h = data->texs[NO].tex->height;
		data->text_info.tex_w = data->texs[NO].tex->width;
		data->text_info.side = NO;
	}
	else if (data->dda.side == Y && data->dda.rcst.ray.y > 0)
	{
		data->text_info.tex_h = data->texs[EA].tex->height;
		data->text_info.tex_w = data->texs[EA].tex->width;
		data->text_info.side = EA;
	}
	else if (data->dda.side == Y && data->dda.rcst.ray.y < 0)
	{
		data->text_info.tex_h = data->texs[WE].tex->height;
		data->text_info.tex_w= data->texs[WE].tex->width;
		data->text_info.side = WE;
	}
}

static void	draw_limits(t_game *data, int x)
{
	uint32_t	floor_col;
	uint32_t	ceil_col;
	int			y;

	floor_col = get_rgba(data->floor);
	ceil_col = get_rgba(data->ceiling);
	y = 0;
	while (y < data->dda.draw_start)
	{
		if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
			mlx_put_pixel(data->mlx.img, x, y, ceil_col);
		y++;
	}
	while (y < HEIGHT)
	{
		if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
			mlx_put_pixel(data->mlx.img, x, y, floor_col);
		y++;
	}
}
