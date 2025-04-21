# include "../../includes/cub3d.h"

static int parse_map_lines_helper(t_game *game,
			char *line, int fd)
{
	if (!parse_map_lines(fd, line, &game->map))
	{
		free(line);
		close(fd);
		return (0);
	}
	free(line);
	close(fd);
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

static void	init_game(t_config *cfg)
{
	cfg->n_texture = NULL;
	cfg->s_texture = NULL;
	cfg->e_texture = NULL;
	cfg->w_texture = NULL;
	cfg->floor_color = (t_color){-1, -1, -1};
	cfg->ceiling_color = (t_color){-1, -1, -1};
}

int	parse_cub_file(const char *filepath, t_game *game)
{
	int		fd;
	char	*line;

	fd = open(filepath, O_RDONLY);
	if (fd < 0)
		return (printf("Error\n%s\n", strerror(errno)), 0);
	init_game(&game->config);
	line = get_next_line(fd);
	while (line)
	{
		if (!is_empty_line(line))
		{
			if (game->config.config_count == 6)
				return (parse_map_lines_helper(game, line, fd));
			else if (is_config_line(line))
			{
				if (parse_config_line_helper(game, line, fd))
					return (0);
			}
			else
				invalid_line(line, fd);
		}
		free(line);
		line = get_next_line(fd);
	}
	free(line);
	return (close(fd), 1);
}
