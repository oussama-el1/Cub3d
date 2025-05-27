/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:19:11 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/26 11:05:13 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	is_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N'
		|| c == 'S' || c == 'E' || c == 'W' || c == ' ');
}

static bool	is_dir(char c)
{
	return (c == 'N' || c == 'E' || c == 'W' || c == 'S');
}

static void	set_player_dir(t_player *p, char dir)
{
	if (dir == 'N')
		*p = (t_player){{p->pos.x, p->pos.y}, {-1, 0}, {0, 0.66}};
	else if (dir == 'S')
		*p = (t_player){{p->pos.x, p->pos.y}, {1, 0}, {0, -0.66}};
	else if (dir == 'E')
		*p = (t_player){{p->pos.x, p->pos.y}, {0, 1}, {0.66, 0}};
	else if (dir == 'W')
		*p = (t_player){{p->pos.x, p->pos.y}, {0, -1}, {-0.66, 0}};
}

static bool	find_player_helper(t_map *map, int i, int j, int *found)
{
	char	c;

	c = map->map[i][j];
	if (!is_map_char(c))
	{
		printf("Error\nInvalid character in map: %c\n", c);
		return (false);
	}
	if (is_dir(c))
	{
		(*found)++;
		map->player.pos.x = i + 0.25;
		map->player.pos.y = j + 0.25;
		set_player_dir(&map->player, c);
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
