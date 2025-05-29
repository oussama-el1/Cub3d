/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_walls.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 06:20:29 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/29 06:35:16 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

uint32_t	get_color(int r, int g, int b, int alpha)
{
	return (r << 24 | g << 16 | b << 8 | alpha);
}

uint8_t	get_alpha(t_game *game, int id)
{
	uint8_t	alpha;

	alpha = fmaxf(100, fminf(255, 255
				- (game->rays[id].hit.distance / 600) * 205));
	if (alpha < 50)
		alpha = 50;
	return (alpha);
}

void	render_walls(t_game *game)
{
	t_ray	*ray;
	float	wall_height;
	float	corrected_dist;
	int		i;

	i = 0;
	while (i < NUM_RAYS)
	{
		ray = &game->rays[i];
		corrected_dist = ray->hit.distance
			* cos(ray->angle - game->map.player.a);
		wall_height = (TILE / corrected_dist)
			* ((WIDTH / 2) / tan(FOV / 2));
		ray->corrected_d = corrected_dist;
		draw_column(game, (int)wall_height, i);
		i++;
	}
}
