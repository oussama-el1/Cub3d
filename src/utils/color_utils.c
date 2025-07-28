/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 10:07:23 by yslami            #+#    #+#             */
/*   Updated: 2025/07/28 09:22:24 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	is_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S'
		|| c == 'E' || c == 'W' || c == ' ');
}

bool	is_dir(char c)
{
	return (c == 'N' || c == 'E' || c == 'W' || c == 'S');
}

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

	tex = data->texs[data->text_info.side].tex;
	index = (texy * tex->width + texx) * 4;
	color.r = tex->pixels[index + 0];
	color.g = tex->pixels[index + 1];
	color.b = tex->pixels[index + 2];
	return (color.r << 24 | color.g << 16 | color.b << 8 | 255);
}
