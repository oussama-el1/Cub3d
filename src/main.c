/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 16:38:55 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/04/26 05:58:51 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

bool	validate_file_ext(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (false);
	return (!ft_strcmp(filename + len - 4, ".cub"));
}

void	delete_textures(t_game *game)
{
	if (game->config.n_texture_ptr)
		mlx_delete_texture(game->config.n_texture_ptr);
	if (game->config.s_texture_ptr)
		mlx_delete_texture(game->config.s_texture_ptr);
	if (game->config.e_texture_ptr)
		mlx_delete_texture(game->config.e_texture_ptr);
	if (game->config.w_texture_ptr)
		mlx_delete_texture(game->config.w_texture_ptr);
}

void	free_game(t_game *game)
{
	int	i;

	if (game->config.n_texture)
		free(game->config.n_texture);
	if (game->config.s_texture)
		free(game->config.s_texture);
	if (game->config.e_texture)
		free(game->config.e_texture);
	if (game->config.w_texture)
		free(game->config.w_texture);
	if (game->map.lines)
	{
		i = 0;
		while (i < game->map.height)
		{
			free(game->map.lines[i]);
			i++;
		}
		free(game->map.lines);
	}
	delete_textures(game);
	if (game->mlx)
		mlx_terminate(game->mlx);
	if (game->img)
		mlx_delete_image(game->mlx, game->img);
}

void	print_map(t_game game)
{
	int	i;

	i = 0;
	printf("---------- parsing result ----------\n");
	printf("North texture: %s\n", game.config.n_texture);
	printf("South texture: %s\n", game.config.s_texture);
	printf("East texture: %s\n", game.config.e_texture);
	printf("West texture: %s\n", game.config.w_texture);
	printf("Floor color: %d, %d, %d\n", game.config.floor_color.r,
		game.config.floor_color.g, game.config.floor_color.b);
	printf("Ceiling color: %d, %d, %d\n", game.config.ceiling_color.r,
		game.config.ceiling_color.g, game.config.ceiling_color.b);
	printf("Map height: %d\n", game.map.height);
	printf("Map width: %d\n", game.map.width);
	while (i < game.map.height)
	{
		printf("Map line %d: %s|\n", i + 1, game.map.lines[i]);
		i++;
	}
	printf("---------- end of parsing result ----------\n");
}

void f()
{
	system("leaks cub3d");
}

int	main(int ac, char **av)
{
	t_game	game;

	atexit(f);
	if (ac != 2)
	{
		printf("Error\nInvalid number of");
		printf("arguments\nUsage: ./cub3D ./map.cub\n");
		return (1);
	}
	if (!validate_file_ext(av[1]))
		return (printf("Error\nInvalid file extention\n"), 1);
	if (!parse_cub_file(av[1], &game))
	{
		free_game(&game);
		return (1);
	}
	if (!init_mlx(&game))
	{
		free_game(&game);
		return (1);
	}
	print_map(game);
	free_game(&game);
	return (0);
}
