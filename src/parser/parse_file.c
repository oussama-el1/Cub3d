# include "../../includes/cub3d.h"

static int	parse_map_lines_helper(t_game *game,
			char *line, int fd)
{
	while (line && is_empty_line(line))
	{
		free(line);
		line = get_next_line(fd);
	}
	if (!line)
	{
		printf("Error\nEmpty map\n");
		close(fd);
		return (0);
	}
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

static int	parse_config_line_helper(t_game *game,
			char *line, int fd)
{
	if (!parse_config_line(line, &game->config))
	{
		free(line);
		close(fd);
		return (0);
	}
	game->config.config_count++;
	return (1);
}

static int invalid_line(char *line, int fd)
{
	printf("Error\nInvalid config or misplaced line: %s\n", line);
	free(line);
	close(fd);
	return (0);
}

static void	init_game(t_game *g)
{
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

int	parse_cub_file(const char *filepath, t_game *game)
{
	int		fd;
	char	*line;

	fd = open(filepath, O_RDONLY);
	if (fd < 0)
		return (printf("Error\n%s\n", strerror(errno)), 0);

	init_game(game);
	line = get_next_line(fd);
	if (!line)
	{
		printf("Error\nEmpty file\n");
		close(fd);
		return (0);
	}
	while (line && game->config.config_count < 6)
	{
		remove_newline(&line);
		if (!is_empty_line(line))
		{
			if (is_config_line(line))
			{
				if (!parse_config_line_helper(game, line, fd))
					return (0);
			}
			else
				return (invalid_line(line, fd));
		}
		free(line);
		line = get_next_line(fd);
	}
	if (game->config.config_count < 6)
	{
		free(line);
		close(fd);
		return (printf("Error\nMissing configuration lines\n"), 0);
	}
	if (!parse_map_lines_helper(game, line, fd))
		return (0);
	return (1);
}
