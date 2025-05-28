/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:11:35 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 16:54:18 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	add_map_line(t_map *map, char *line)
{
	t_list	*node;
	char	*dup;

	dup = ft_strdup(line);
	if (!dup)
		return (false);
	node = ft_lstnew(dup);
	ft_lstadd_back(&map->lines, node);
	map->height++;
	return (true);
}

static bool	is_map_last(int fd)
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
		printf("Error\nInvalid map format\n");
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
			return (free(line), is_map_last(fd));
		len = ft_strlen(line);
		if (len > map->width)
			map->width = len;
		if (!add_map_line(map, line))
			return (free(line), false);
		free(line);
		line = get_next_line(fd);
	}
	return (true);
}

bool	validate_file_ext(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (false);
	return (!ft_strcmp(filename + len - 4, ".cub"));
}

int	cub_parse(int ac, char **av, t_game *game)
{
	if (ac != 2)
	{
		printf("Error\nInvalid number of");
		printf("arguments\nUsage: ./cub3D ./map.cub\n");
		return (1);
	}
	if (!validate_file_ext(av[1]))
		return (printf("Error\nInvalid file extention\n"), 1);
	if (!parse_cub_file(av[1], game))
		return (free_game(game), 1);
	if (!inherit_from_map(&game->map, &game->data))
		return (free_game(game), 1);
	return (0);
}
