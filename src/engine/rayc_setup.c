/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rayc_setup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 18:37:45 by yslami            #+#    #+#             */
/*   Updated: 2025/05/27 21:28:25 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	draw_limits(t_data *data, int x);
static void	hitted_side(t_data *data);

static void	draw_text0(t_data *data)
{
	double	wall_hit_x;

	if (data->dda.side == X)
		wall_hit_x = data->pl.pos.y + data->dda.perp_wall_dist * data->dda.rcst.ray.y;
	else
		wall_hit_x = data->pl.pos.x + data->dda.perp_wall_dist * data->dda.rcst.ray.x;
	wall_hit_x -= floor(wall_hit_x);
	// text_hit_offset
}

void	draw_text(t_data *data, int x)
{
	double	step;
	double	texpos;
	int		y;
	int		color;

	draw_limits(data, x);
	draw_text0(data);
	step = 1.0 * data-> / dda_->line_height;
	texpos = (dda_->draw_start - HEIGHT / 2 + data->dda.line_height / 2) * step;
	y = dda_->draw_start;
	while (y < dda_->draw_end + 1)
	{
		data->texy = (int)texpos & (data->tex_h - 1);
		texpos += step;
		color = get_color(data, dda_, rc);
		if (dda_->side == 1)
			color = (color >> 1) & 8355711;
		data->addr[y * WIN_WIDTH + x] = color;
		y++;
	}
}

static void	hitted_side(t_data *data)
{
	if (data->dda.side == X && data->dda.rcst.ray.x > 0)// sud
	{
		data->tex_h = data->texs[WE].tex->height;
		data->tex_w = data->texs[WE].tex->width;
	}
	else if (data->dda.side == X && data->dda.rcst.ray.x < 0)
	{
		data->tex_h = data->texs[EA].tex->height;
		data->tex_w = data->texs[EA].tex->width;
	}
	else if (data->dda.side == Y && data->dda.rcst.ray.y > 0)
	{
		data->tex_h = data->texs[SO].tex->height;
		data->tex_w = data->texs[SO].tex->width;
	}
	else if (data->dda.side == Y && data->dda.rcst.ray.y < 0)
	{
		data->tex_h = data->texs[NO].tex->height;
		data->tex_w = data->texs[NO].tex->width;
	}
}

static void	draw_limits(t_data *data, int x)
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
