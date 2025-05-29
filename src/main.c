/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 16:38:55 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/29 01:15:01 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

static bool	validate_file_ext(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (false);
	return (!ft_strcmp(filename + len - 4, ".cub"));
}

static void	free_game(t_game *game)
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
	if (game->map.map)
	{
		i = 0;
		while (i < game->map.height)
		{
			free(game->map.map[i]);
			i++;
		}
	}
	delete_textures(game);
	if (game->img)
		mlx_delete_image(game->mlx, game->img);
	if (game->mlx)
		mlx_terminate(game->mlx);
}

int	main(int ac, char **av)
{
	t_game	game;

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
	free_game(&game);
	return (0);
}
