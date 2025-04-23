# include "../../includes/cub3d.h"

bool	start_map_parsing(char *line);
bool	parse_map_lines(int fd, char *first_line, t_map *map);
bool	add_map_line(t_map *map, char *line);

bool	add_map_line(t_map *map, char *line)
{
	char	**new_lines;
	char	*dup;
	int		i;

	dup = ft_strdup(line);
	if (!dup)
		return (false);
	new_lines = malloc(sizeof(char *) * (map->height + 2));
	if (!new_lines)
	{
		free(dup);
		return (false);
	}
	i = 0;
	while (i < map->height)
	{
		new_lines[i] = map->lines[i];
		i++;
	}
	new_lines[i++] = dup;
	new_lines[i] = NULL;
	free(map->lines);
	map->lines = new_lines;
	map->height++;
	return (true);
}

bool is_map_last(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line && is_empty_line(line))
	{
		free(line);
		line = get_next_line(fd);
	}
	if (line)
	{
		free(line);
		printf("Error:\nMisplaced line in or after map\n");
		return (false);
	}
	return (true);
}

bool	parse_map_lines(int fd, char *first_line, t_map *map)
{
	char	*line;
	int		len;

	remove_newline(&first_line);
	len = ft_strlen(first_line);
	if (len > map->width)
		map->width = len;
	if (!add_map_line(map, first_line))
		return (false);
	line = get_next_line(fd);
	while (line)
	{
		remove_newline(&line);
		if (is_empty_line(line))
		{
			free(line);
			return (is_map_last(fd));
		}
		len = ft_strlen(line);
		if (len > map->width)
			map->width = len;
		if (!add_map_line(map, line))
		{
			free(line);
			return (false);
		}
		free(line);
		line = get_next_line(fd);
	}
	return (true);
}
