/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 16:38:55 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 22:56:03 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// void f(void)
// {
// 	system("leaks cub3d");
// }

int	main(int ac, char **av)
{
	t_game	game;

	// atexit(f);
	if (cub_parse(ac, av, &game))
		return (1);
	printf("finish parsing\n");
	if (!init_mlx(&game.data, game.map))
		return (free_game(&game), 1);
	raycast(&game.data);
	mlx_loop_hook(game.data.mlx.mlx_ptr, raycast, &game.data);
	mlx_loop_hook(game.data.mlx.mlx_ptr, move_shape, &game.data);
	mlx_loop(game.data.mlx.mlx_ptr);
	free_game(&game);
	return (0);
}
