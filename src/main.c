/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 16:38:55 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/27 11:37:21 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int ac, char **av)
{
	t_game	game;

	if (cub_parse(ac, av, &game))
		return (1);
	if (!init_mlx(&game.data, game.map))
	{
		free_game(&game);
		return (1);
	}
	raycast(&game.data);
	mlx_loop(&game.data.mlx.mlx_ptr);
	free_game(&game);
	return (0);
}
