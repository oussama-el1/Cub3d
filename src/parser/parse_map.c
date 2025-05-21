/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:11:35 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/21 17:58:19 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

bool	start_map_parsing(char *line);
bool	parse_map_lines(int fd, char *first_line, t_map *map);
bool	add_map_line(t_map *map, char *line);

bool	add_map_line(t_map *map, char *line)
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
