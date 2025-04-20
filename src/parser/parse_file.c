# include "../../includes/cub3d.h"

int	parse_cub_file(const char *filepath, t_game *game)
{
	int		fd;
	char	*line;

	fd = open(filepath, O_RDONLY);
	if (fd < 0)
	{
		printf("Error\n%s\n", strerror(errno));
		return (0);
	}
	game->config.config_count = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (!is_empty_line(line))
		{
			if (game->config.config_count == 6)
			{
				if (!parse_map_lines(fd, line, &game->map))
				{
					free(line);
					close(fd);
					return (0);
				}
				free(line);
				break;
			}
			else if (is_config_line(line))
			{
				if (!parse_config_line(line, &game->config))
				{
					free(line);
					close(fd);
					return (0);
				}
				game->config.config_count++;
			}
			else
			{
				printf("Error\nInvalid config or misplaced line: %s\n", line);
				free(line);
				close(fd);
				return (0);
			}
		}
		free(line);
		line = get_next_line(fd);
	}

	close(fd);
	return (1);
}
