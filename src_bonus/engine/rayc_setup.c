/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rayc_setup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 18:37:45 by yslami            #+#    #+#             */
/*   Updated: 2025/06/03 02:45:10 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void	draw_limits(t_game *data, int x);
static void	hitted_side(t_game *data);
static void	draw_text0(t_game *data);

void	draw_text(t_game *data, int x)
{
	double		step;
	double		texpos;
	int			y;
	uint32_t	color;
	uint8_t		alpha;

	draw_limits(data, x);
	draw_text0(data);
	step = 1.0 * data->text_info.tex_h / data->dda.line_height;
	texpos = (data->dda.draw_start - HEIGHT / 2 + data->dda.line_height / 2) \
		* step;
	y = data->dda.draw_start;
	alpha = get_alpha(data->dda.perp_wall_dist);
	while (y < data->dda.draw_end + 1)
	{
		data->text_info.tex_y = (int)texpos;
		if (data->text_info.tex_y >= data->text_info.tex_h)
			data->text_info.tex_y = data->text_info.tex_h - 1;
		if (data->text_info.tex_y < 0)
			data->text_info.tex_y = 0;
		texpos += step;
		color = get_col(data, data->text_info.text_offset, \
			data->text_info.tex_y);
		mlx_put_pixel(data->mlx.img, x, y, color | 	alpha);
		y++;
	}
	if (data->dda.door_hit && data->doors.status != CLOSED)
	{
		// --------- draw door ----------
		draw_limits(data, x); // if needed
		data->dda.perp_wall_dist = data->dda.door_dist;
		data->dda.map_x = data->dda.door_x;
		data->dda.map_y = data->dda.door_y;
		update_start_end_draw(data);
		draw_text0(data);
		double step = 1.0 * data->text_info.tex_h / data->dda.line_height;
		double texpos = (data->dda.draw_start - HEIGHT / 2 + data->dda.line_height / 2) * step;
		int y = data->dda.draw_start;
		while (y < data->dda.draw_end)
		{
			data->text_info.tex_y = (int)texpos;
			texpos += step;
			uint32_t color = get_col(data, data->text_info.text_offset, data->text_info.tex_y);
			mlx_put_pixel(data->mlx.img, x, y, color);
			y++;
		}

		// --------- draw wall behind door ----------
		// Resume DDA from door tile
		int wall_found = 0;
		while (!wall_found)
		{
			if (data->dda.side_dist.x < data->dda.side_dist.y)
			{
				data->dda.side_dist.x += data->dda.delta_dist.x;
				data->dda.map_x += data->dda.step_x;
				data->dda.side = X;
			}
			else
			{
				data->dda.side_dist.y += data->dda.delta_dist.y;
				data->dda.map_y += data->dda.step_y;
				data->dda.side = Y;
			}

			if (data->map_arr[data->dda.map_x][data->dda.map_y] == 1)
			{
				data->dda.perp_wall_dist = (data->dda.side == X)
					? data->dda.side_dist.x - data->dda.delta_dist.x
					: data->dda.side_dist.y - data->dda.delta_dist.y;
				wall_found = 1;
			}
		}

		update_start_end_draw(data);
		draw_text0(data);
		step = 1.0 * data->text_info.tex_h / data->dda.line_height;
		texpos = (data->dda.draw_start - HEIGHT / 2 + data->dda.line_height / 2) * step;
		y = data->dda.draw_start;
		while (y < data->dda.draw_end)
		{
			data->text_info.tex_y = (int)texpos;
			texpos += step;
			uint32_t color = get_col(data, data->text_info.text_offset, data->text_info.tex_y);
			mlx_put_pixel(data->mlx.img, x, y, color);
			y++;
		}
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
	data->text_info.text_offset = floor(data->text_info.wall_hit_x * \
		(double)data->text_info.tex_w);
	if (data->dda.side == X && data->dda.rcst.ray.x > 0)
		data->text_info.text_offset = (double)data->text_info.tex_w - \
			data->text_info.text_offset - 1;
	if (data->dda.side == Y && data->dda.rcst.ray.y < 0)
		data->text_info.text_offset = (double)data->text_info.tex_w - \
			data->text_info.text_offset - 1;
}

static void	hitted_side(t_game *data)
{
	if (data->dda.hit == 2 && data->doors.assets)
	{
		data->text_info.tex_h = data->doors.assets[data->doors.current_frame]->height;
		data->text_info.tex_w = data->doors.assets[data->doors.current_frame]->width;
		data->text_info.side = DOOR;
	}
	else if (data->dda.side == X && data->dda.rcst.ray.x > 0)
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
