/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 10:07:23 by yslami            #+#    #+#             */
/*   Updated: 2025/07/28 11:03:06 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

uint8_t	get_alpha(double dist)
{
	uint8_t		alpha;
	double		t;

	if (dist < 0.0)
		dist = 0.0;
	if (dist > MAX_DIST)
		dist = MAX_DIST;
	t = dist / MAX_DIST;
	alpha = (uint8_t)(MIN_ALPHA + (1.0 - t) * (MAX_ALPHA - MIN_ALPHA));
	return (alpha);
}

uint32_t	get_col(t_game *data, int texx, int texy)
{
	int				index;
	t_color			color;
	mlx_texture_t	*tex;

	if (data->text_info.side == DOOR)
		tex = data->doors.assets[data->doors.c_frame];
	else
		tex = data->texs[data->text_info.side].tex;
	index = (texy * tex->width + texx) * tex->bytes_per_pixel;
	color.r = tex->pixels[index + 0];
	color.g = tex->pixels[index + 1];
	color.b = tex->pixels[index + 2];
	color.a = tex->pixels[index + 3];
	return (color.r << 24 | color.g << 16 | color.b << 8 | color.a);
}
