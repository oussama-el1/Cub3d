/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:11:35 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/29 17:56:59 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	add_map_line(t_map *map, char *line, int fd)
{
	t_list	*node;
	char	*dup;

	dup = ft_strdup(line);
	if (!dup)
		(free(line), close(fd), ft_lstclear(&map->lines, free), exit_game());
	node = ft_lstnew(dup);
	if (!node)
	{
		(free(dup), free(line), close(fd), ft_lstclear(&map->lines, free));
		exit_game();
	}
	ft_lstadd_back(&map->lines, node);
	map->height++;
	free(line);
}

static bool	is_map_last(int fd, char *line0)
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
		(free(line), free(line0), printf("Error\nInvalid map format\n"));
		(close(fd), exit_game());
	}
	free(line0);
	return (true);
}

void	parse_map_lines(int fd, char *first_line, t_map *map)
{
	char	*line;
	int		len;

	remove_newline(&first_line);
	len = ft_strlen(first_line);
	if (len > map->width)
		map->width = len;
	add_map_line(map, first_line, fd);
	line = get_next_line(fd);
	while (line)
	{
		remove_newline(&line);
		if (is_empty_line(line) && is_map_last(fd, line))
			break ;
		len = ft_strlen(line);
		if (len > map->width)
			map->width = len;
		add_map_line(map, line, fd);
		line = get_next_line(fd);
	}
	close(fd);
}

bool	validate_file_ext(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (false);
	return (!ft_strcmp(filename + len - 4, ".cub"));
}

bool	is_valid_number(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+')
		i++;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (false);
		i++;
	}
	return (true);
}
