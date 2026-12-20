/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 13:30:35 by yslami            #+#    #+#             */
/*   Updated: 2025/07/28 11:01:21 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void	free_textures_and_paths(t_game *game);
static void	free_maps(t_game *game);

void	exit_game(void)
{
	t_game	*game;
	int		status;

	game = game_instance_manager(NULL);
	if (!game)
		exit(EXIT_FAILURE);
	status = EXIT_FAILURE;
	if (game->running)
		status = EXIT_SUCCESS;
	free_maps(game);
	free_textures_and_paths(game);
	if (game->text_info.alloc & ALLOC_IMAGE)
		mlx_delete_image(game->mlx.mlx_ptr, game->mlx.img);
	if (game->text_info.alloc & ALLOC_WINDOW)
		mlx_terminate(game->mlx.mlx_ptr);
	if (game->text_info.alloc & ALLOC_GUN)
		clear_gun_frames(game, -1);
	free(game);
	exit(status);
}

static void	free_textures_and_paths(t_game *game)
{
	if (game->text_info.alloc & ALLOC_TEXTURES)
		free_loaded_textures(game, DIR_N, game->doors.doors_count);
	if (game->text_info.alloc & ALLOC_TEXS)
		free_texs(game->texs);
}

static void	free_maps(t_game *game)
{
	if (game->text_info.alloc & ALLOC_MAP)
		free_2dmap((void **)game->map.map, game->map.height);
	if (game->text_info.alloc & ALLOC_MAP_ARR)
		free_2dmap((void **)game->map_arr, game->map.height);
}
