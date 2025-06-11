/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rayc_setup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: root <root@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 18:37:45 by yslami            #+#    #+#             */
/*   Updated: 2025/06/11 19:31:21 by root             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void	hitted_side(t_game *data);
static void	draw_text0(t_game *data, int door_flag);
static void	draw_door(t_game *data, int x);
static void	set_wall_side(t_game *data, t_dir dir);

void	draw_text(t_game *data, int x)
{
	uint8_t		alpha;
	uint32_t	color;
	double		texpos;
	int			y;

	draw_limits(data, x);
	draw_text0(data, 0);
	texpos = (data->dda.draw_start - HEIGHT / 2 + data->dda.line_height / 2)
		* (1.0 * data->text_info.tex_h / data->dda.line_height);
	y = data->dda.draw_start;
	alpha = get_alpha(data->dda.perp_wall_dist);
	while (y < data->dda.draw_end)
	{
		data->text_info.tex_y = (int)texpos;
		if (data->text_info.tex_y >= data->text_info.tex_h)
			data->text_info.tex_y = data->text_info.tex_h - 1;
		if (data->text_info.tex_y < 0)
			data->text_info.tex_y = 0;
		texpos += (1.0 * data->text_info.tex_h / data->dda.line_height);
		color = get_col(data, data->text_info.text_offset,
				data->text_info.tex_y);
		mlx_put_pixel(data->mlx.img, x, y, color | alpha);
		y++;
	}
	if (data->dda.door_hit == 2)
		draw_door(data, x);
}

static void	draw_text0(t_game *data, int door_flag)
{
	int	side;

	if (door_flag)
		side = data->dda.door_side;
	else
		side = data->dda.side;
	if (side == X)
		data->text_info.wall_hit_x = data->pl.pos.y + data->dda.perp_wall_dist \
			* data->dda.rcst.ray.y;
	else
		data->text_info.wall_hit_x = data->pl.pos.x + data->dda.perp_wall_dist \
			* data->dda.rcst.ray.x;
	data->text_info.wall_hit_x -= floor(data->text_info.wall_hit_x);
	if (!door_flag)
		hitted_side(data);
	else
	{
		data->text_info.tex_h = data->doors.assets[data->doors.c_frame]->height;
		data->text_info.tex_w = data->doors.assets[data->doors.c_frame]->width;
		data->text_info.side = DOOR;
	}
	data->text_info.text_offset = floor(data->text_info.wall_hit_x * \
		data->text_info.tex_w);
	if (side == X && data->dda.rcst.ray.x > 0)
		data->text_info.text_offset = (double)data->text_info.tex_w - \
			data->text_info.text_offset - 1;
	if (side == Y && data->dda.rcst.ray.y < 0)
		data->text_info.text_offset = (double)data->text_info.tex_w - \
			data->text_info.text_offset - 1;
}

static void	draw_door(t_game *data, int x)
{
	uint8_t		alpha;
	uint32_t	door_color;
	double		texpos;
	int			y;

	data->dda.perp_wall_dist = data->dda.door_dist;
	data->dda.line_height = (int)HEIGHT / data->dda.perp_wall_dist;
	update_start_end_draw(data);
	draw_text0(data, 1);
	texpos = (data->dda.draw_start - HEIGHT / 2 + data->dda.line_height / 2)
		* (1.0 * data->text_info.tex_h / data->dda.line_height);
	alpha = get_alpha(data->dda.perp_wall_dist);
	y = data->dda.draw_start;
	while (y < data->dda.draw_end)
	{
		data->text_info.tex_y = (int)texpos;
		if (data->text_info.tex_y >= data->text_info.tex_h)
			data->text_info.tex_y = data->text_info.tex_h - 1;
		if (data->text_info.tex_y < 0)
			data->text_info.tex_y = 0;
		door_color = get_col(data, data->text_info.text_offset,
				data->text_info.tex_y);
		if ((door_color & 0x00FFFFFF) != 0)
			mlx_put_pixel(data->mlx.img, x, y, door_color | alpha);
		texpos += (1.0 * data->text_info.tex_h / data->dda.line_height);
		y++;
	}
}

static void	hitted_side(t_game *data)
{
	if ((data->dda.door_hit == 1) && data->doors.assets)
	{
		data->text_info.tex_h = data->doors.assets[data->doors.c_frame]->height;
		data->text_info.tex_w = data->doors.assets[data->doors.c_frame]->width;
		data->text_info.side = DOOR;
	}
	else if (data->dda.side == X && data->dda.rcst.ray.x > 0)
		set_wall_side(data, SO);
	else if (data->dda.side == X && data->dda.rcst.ray.x < 0)
		set_wall_side(data, NO);
	else if (data->dda.side == Y && data->dda.rcst.ray.y > 0)
		set_wall_side(data, EA);
	else if (data->dda.side == Y && data->dda.rcst.ray.y < 0)
		set_wall_side(data, WE);
}

static void	set_wall_side(t_game *data, t_dir dir)
{
	data->text_info.tex_h = data->texs[dir].tex->height;
	data->text_info.tex_w = data->texs[dir].tex->width;
	data->text_info.side = dir;
}
