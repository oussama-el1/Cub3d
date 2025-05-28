/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/18 11:03:44 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 06:28:42 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	mini_map(t_game *game)
{
	set_background(game);
	draw_2dmap(game);
	draw_player(game);
}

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
	clear_image(game, 0x222831FF);
	cast_rays(game);
	render_walls(game);
	if (!mlx_loop_hook(game->mlx, key_hook, game))
		return (printf("Error\n%s\n", mlx_strerror(mlx_errno)), false);
	mlx_loop(game->mlx);
	return (true);
}
