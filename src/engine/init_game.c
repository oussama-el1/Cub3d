/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 10:34:34 by yslami            #+#    #+#             */
/*   Updated: 2025/05/31 16:34:13 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static	void	init_members(t_game *game);

t_game	*init_game(void)
{
	t_game	*game;

	game = malloc(sizeof(t_game));
	if (!game)
	{
		perror("Error: malloc failed");
		exit(EXIT_FAILURE);
	}
	ft_bzero(game, sizeof(t_game));
	game_instance_manager(game);
	init_members(game);
	return (game);
}

void	init_mlx(t_game *game)
{
	game->mlx.mlx_ptr = mlx_init(WIDTH, HEIGHT, "roblox", false);
	if (!game->mlx.mlx_ptr)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		exit_game();
	}
	game->text_info.alloc |= ALLOC_WINDOW;
	game->mlx.img = mlx_new_image(game->mlx.mlx_ptr, WIDTH, HEIGHT);
	if (!game->mlx.img)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		exit_game();
	}
	game->text_info.alloc |= ALLOC_IMAGE;
	if (mlx_image_to_window(game->mlx.mlx_ptr, game->mlx.img, 0, 0) == -1)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		exit_game();
	}
}

static	void	init_members(t_game *game)
{
	game->map.game = game;
	game->floor = (t_color){INVALID_COLOR, INVALID_COLOR, INVALID_COLOR};
	game->ceiling = (t_color){INVALID_COLOR, INVALID_COLOR, INVALID_COLOR};
	game->texs = (t_tex *)malloc(DIR_N * sizeof(t_tex));
	if (!game->texs)
		exit_game();
	ft_bzero(game->texs, DIR_N * sizeof(t_tex));
	game->text_info.alloc |= ALLOC_TEXS;
	game->text_info.start_time = get_time();
}

t_game	*game_instance_manager(t_game *game)
{
	static t_game	*instance = NULL;

	if (game)
		instance = game;
	return (instance);
}
