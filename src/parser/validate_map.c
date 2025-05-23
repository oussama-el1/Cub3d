/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:19:11 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/22 23:05:13 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

bool	validate_map(t_map *map);
bool	is_map_char(char c);
bool	is_map_closed(t_map *map);
bool	find_player(t_map *map);

bool	is_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N'
		|| c == 'S' || c == 'E' || c == 'W' || c == ' ');
}

static bool	find_player_helper(t_map *map, int i, int j, int *found)
{
	if (!is_map_char(map->map[i][j]))
	{
		printf("Error\nInvalid character in map: %c\n", map->map[i][j]);
		return (false);
	}
	else if (map->map[i][j] == 'N' || map->map[i][j] == 'S'
		|| map->map[i][j] == 'E' || map->map[i][j] == 'W')
	{
		(*found)++;
		map->player.x = j * TILE;
		map->player.y = i * TILE;
		map->player.dir = map->map[i][j];
		if (map->player.dir == 'N')
			map->player.a = 3 * PI / 2;
		else if (map->player.dir == 'S')
			map->player.a = PI / 2;
		else if (map->player.dir == 'E')
			map->player.a = 0;
		else if (map->player.dir == 'W')
			map->player.a = PI;
		map->player.dx = cos(map->player.a) * 5;
		map->player.dx = sin(map->player.a) * 5;
	}
	return (true);
}

bool	find_player(t_map *map)
{
	int	found;
	int	i;
	int	j;

	found = 0;
	i = 0;
	while (i < map->height)
	{
		j = 0;
		while (j < map->width)
		{
			if (!find_player_helper(map, i, j, &found))
				return (false);
			j++;
		}
		i++;
	}
	if (found > 1 || found == 0)
	{
		printf("Error\nMap must contain exactly one player\n");
		return (false);
	}
	return (true);
}

bool	is_map_closed(t_map *map)
{
	int		y;
	int		x;
	char	c;

	y = 0;
	while (y < map->height)
	{
		x = -1;
		while (++x < map->width)
		{
			c = map->map[y][x];
			if (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W')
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
		y++;
	}
	return (true);
}

bool	validate_map(t_map *map)
{
	if (!find_player(map))
		return (false);
	if (!is_map_closed(map))
	{
		printf("Error\nMap is not surrounded by walls\n");
		return (false);
	}
	return (true);
}
