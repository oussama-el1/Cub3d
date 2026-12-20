/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 16:42:22 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/27 21:05:45 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	create_2dmap(t_map *map)
{
	t_list	*curr;
	char	**newmap;
	int		i;

	newmap = (char **)malloc(sizeof(char *) * (map->height + 1));
	if (!newmap)
		exit_game();
	i = 0;
	curr = map->lines;
	while (curr)
	{
		newmap[i] = ft_strdup((char *)curr->content);
		if (!newmap[i])
		{
			(free_2dmap((void **)newmap, i), ft_lstclear(&map->lines, free));
			exit_game();
		}
		curr = curr->next;
		i++;
	}
	newmap[i] = NULL;
	map->map = newmap;
	map->game->text_info.alloc |= ALLOC_MAP;
	ft_lstclear(&map->lines, free);
}

static void	parse_map_section(t_game *game, int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line && is_empty_line(line))
	{
		free(line);
		line = get_next_line(fd);
	}
	if (!line)
		(printf("Error\nEmpty map\n"), close(fd), exit_game());
	parse_map_lines(fd, line, &game->map);
	create_2dmap(&game->map);
	if (!pad_map_lines(&game->map))
		(printf("Error\nFailed to pad map lines\n"), exit_game());
	validate_map(&game->map);
}

static void	handle_config_line(t_game *game, char *line, int fd)
{
	remove_newline(&line);
	if (!is_empty_line(line))
	{
		if (is_config_line(line))
		{
			if (!parse_config_line(line, game))
				(free(line), close(fd), exit_game());
			game->map.config_count++;
		}
		else
		{
			(free(line), close(fd));
			printf("Error\nInvalid config or misplaced line\n");
			exit_game();
		}
	}
	free(line);
}

static void	parse_config_section(t_game *game, int fd)
{
	char	*line;

	line = get_next_line(fd);
	if (!line)
		(printf("Error\nEmpty file\n"), close(fd), exit_game());
	while (line && game->map.config_count < 6)
	{
		handle_config_line(game, line, fd);
		if (game->map.config_count != 6)
			line = get_next_line(fd);
	}
	if (game->map.config_count < 6)
	{
		(free(line), close(fd));
		(printf("Error\nMissing configuration lines\n"), exit_game());
	}
}

t_game	*cub_parse(int ac, char **av)
{
	t_game	*game;
	int		fd;

	if (ac != 2)
	{
		printf("Error\nInvalid number of ");
		(printf("arguments\nUsage: ./cub3D ./map.cub\n"), exit(EXIT_FAILURE));
	}
	if (!validate_file_ext(av[1]))
		(printf("Error\nInvalid file extension\n"), exit(EXIT_FAILURE));
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
		(printf("Error\n%s\n", strerror(errno)), exit(EXIT_FAILURE));
	game = init_game();
	parse_config_section(game, fd);
	parse_map_section(game, fd);
	load_textures(game);
	inherit_from_map(game);
	return (game);
}
