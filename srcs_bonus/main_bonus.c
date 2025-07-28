/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 16:38:55 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/28 01:13:51 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

void	f(void)
{
	system("leaks cub3d_bonus");
}

static void	init_hooks(t_game *game)
{
	mlx_set_cursor_mode(game->mlx.mlx_ptr, MLX_MOUSE_HIDDEN);
	mlx_loop_hook(game->mlx.mlx_ptr, move_shape, game);
	mlx_close_hook(game->mlx.mlx_ptr, (mlx_closefunc)exit_game, NULL);
}

int	main(int ac, char **av)
{
	t_game	*game;

	atexit(f);
	game = cub_parse(ac, av);
	init_mlx(game);
	raycast(game);
	load_gun_frames(game);
	init_hooks(game);
	mlx_loop(game->mlx.mlx_ptr);
	return (0);
}
