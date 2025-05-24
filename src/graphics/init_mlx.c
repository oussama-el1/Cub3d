/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 11:03:44 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/24 14:40:45 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

bool	init_mlx(t_game *game)
{
	game->mlx = mlx_init(WIDTH, HEIGHT, "Cub3D", true);
	if (!game->mlx)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (false);
	}
	game->img = mlx_new_image(game->mlx, WIDTH, HEIGHT);
	if (!game->img || mlx_image_to_window(game->mlx, game->img, 0, 0) == -1)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (false);
	}
	set_background(game);
	draw_2dmap(game);
	draw_player(game);
	cast_rays(game);
	mlx_key_hook(game->mlx, key_hook, game);
	return (true);
}
