/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 16:42:22 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/13 19:17:27 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static void	init_game(t_game *g)
{
	g->img = NULL;
	g->mlx = NULL;
	g->config.n_texture_ptr = NULL;
	g->config.s_texture_ptr = NULL;
	g->config.w_texture_ptr = NULL;
	g->config.e_texture_ptr = NULL;
	g->config.n_texture = NULL;
	g->config.s_texture = NULL;
	g->config.e_texture = NULL;
	g->config.w_texture = NULL;
	g->config.floor_color = (t_color){-1, -1, -1};
	g->config.ceiling_color = (t_color){-1, -1, -1};
	g->map.height = 0;
	g->map.width = 0;
	g->map.lines = NULL;
}

static int	parse_map_lines_helper(t_game *game, int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line && is_empty_line(line))
	{
		free(line);
		line = get_next_line(fd);
	}
	if (!line)
		return (printf("Error\nEmpty map\n"), close(fd), 0);
	if (!parse_map_lines(fd, line, &game->map))
	{
		free(line);
		close(fd);
		return (0);
	}
	free(line);
	close(fd);
	if (!pad_map_lines(&game->map))
	{
		printf("Error\nFailed to pad map lines\n");
		return (0);
	}
	if (!validate_map(&game->map))
		return (0);
	return (1);
}

static int	handle_config_line(t_game *game, char *line, int fd)
{
	remove_newline(&line);
	if (!is_empty_line(line))
	{
		if (is_config_line(line))
		{
			if (!parse_config_line(line, &game->config))
			{
				free(line);
				close(fd);
				return (0);
			}
			else
				game->config.config_count++;
		}
		else
		{
			free(line);
			close(fd);
			printf("Error\nInvalid config or misplaced line\n");
			return (0);
		}
	}
	free(line);
	return (1);
}

static int	parse_config_section(t_game *game, int fd)
{
	char	*line;

	line = get_next_line(fd);
	if (!line)
		return (printf("Error\nEmpty file\n"), close(fd), 0);
	while (line && game->config.config_count <= 6)
	{
		if (!handle_config_line(game, line, fd))
			return (0);
		if (game->config.config_count <= 6)
			line = get_next_line(fd);
	}
	if (game->config.config_count <= 6)
	{
		free(line);
		close(fd);
		return (printf("Error\nMissing configuration lines\n"), 0);
	}
	return (1);
}

bool	load_textures(t_game *game)
{
	game->config.n_texture_ptr = mlx_load_png(game->config.n_texture);
	game->config.s_texture_ptr = mlx_load_png(game->config.s_texture);
	game->config.e_texture_ptr = mlx_load_png(game->config.e_texture);
	game->config.w_texture_ptr = mlx_load_png(game->config.w_texture);
	if (!game->config.n_texture_ptr || !game->config.s_texture_ptr
		|| !game->config.e_texture_ptr || !game->config.w_texture_ptr)
	{
		delete_textures(game);
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (0);
	}
	return (1);
}

int	parse_cub_file(const char *filepath, t_game *game)
{
	int		fd;

	init_game(game);
	fd = open(filepath, O_RDONLY);
	if (fd < 0)
		return (printf("Error\n%s\n", strerror(errno)), 0);
	if (!parse_config_section(game, fd))
		return (0);
	if (!parse_map_lines_helper(game, fd))
		return (0);
	if (!load_textures(game))
		return (0);
	return (1);
}
