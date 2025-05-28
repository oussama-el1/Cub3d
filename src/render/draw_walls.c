/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_walls.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 14:43:13 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 21:50:10 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"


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
			* cosf(ray->angle - game->map.player.a);
		wall_height = (TILE / corrected_dist)
			* ((WIDTH / 2.0f) / tanf(FOV / 2.0f));
		ray->corrected_d = corrected_dist;
		draw_column(game, wall_height, i);
		i++;
	}
}
