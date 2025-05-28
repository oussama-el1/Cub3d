/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 16:42:22 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 22:53:29 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	create_2dmap(t_map *map)
{
	t_list	*curr;
	char	**newmap;
	int		i;

	newmap = (char **)malloc(sizeof(char *) * (map->height + 1));
	if (!newmap)
		return (false);
	map->alloc |= ALLOC_MAP;
	i = 0;
	curr = map->lines;
	while (curr)
	{
		newmap[i] = ft_strdup((char *)curr->content);
		if (newmap[i])
			
		curr = curr->next;
		i++;
	}
	newmap[i] = NULL;
	map->map = newmap;
	ft_lstclear(&map->lines, free);
	return (true);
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
		return (free(line), close(fd), 0);
	free(line);
	close(fd);
	if (!create_2dmap(&game->map))
		return (false);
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
			if (!parse_config_line(line, &game->data))
			{
				free(line);
				close(fd);
				return (0);
			}
			else
				game->data.config_count++;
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
	while (line && game->data.config_count < 6)
	{
		if (!handle_config_line(game, line, fd))
			return (0);
		if (game->data.config_count != 6)
			line = get_next_line(fd);
	}
	if (game->data.config_count < 6)
	{
		free(line);
		close(fd);
		return (printf("Error\nMissing configuration lines\n"), 0);
	}
	return (1);
}

int	parse_cub_file(const char *filepath, t_game *game)
{
	int		fd;

	if (!init_game(game))
		return (0);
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
