/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_helpers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 10:50:43 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/28 11:06:52 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

bool	parse_config_line(char *line, t_game *data)
{
	char	**splitted;

	splitted = ft_split(line, ' ');
	if (!splitted || !*splitted)
		return (free_split(splitted), false);
	if (texture_identifier(splitted[0]))
		return (give_path(splitted, line, data));
	else if (!ft_strcmp(splitted[0], "F") || !ft_strcmp(splitted[0], "C"))
	{
		if (!ft_strcmp(splitted[0], "F") && !is_color_set(data->floor))
			return (parse_color(splitted, &data->floor));
		else if (!ft_strcmp(splitted[0], "C") && !is_color_set(data->ceiling))
			return (parse_color(splitted, &data->ceiling));
	}
	printf("Error\nDuplicate config identifier: %s\n", splitted[0]);
	return (free_split(splitted), false);
}

bool	is_map_closed(t_map *map)
{
	int		y;
	int		x;
	char	c;

	y = -1;
	while (++y < map->height)
	{
		x = -1;
		while (++x < map->width)
		{
			c = map->map[y][x];
			if (c == '0' || c == 'N' || c == 'S'
				|| c == 'E' || c == 'W' || c == '2')
			{
				if (y == 0 || y == map->height - 1
					|| x == 0 || x == map->width - 1)
					return (false);
				if (map->map[y - 1][x] == ' ' || map->map[y + 1][x] == ' '
					|| map->map[y][x - 1] == ' '
					|| map->map[y][x + 1] == ' ')
					return (false);
			}
		}
	}
	return (true);
}

bool	is_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == '2'
		|| c == 'S' || c == 'E' || c == 'W' || c == ' ');
}

bool	is_dir(char c)
{
	return (c == 'N' || c == 'E' || c == 'W' || c == 'S');
}
