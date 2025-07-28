/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:19:11 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/28 10:58:56 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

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

static void	find_player_helper(t_map *map, int i, int j, int *found)
{
	char	c;

	c = map->map[i][j];
	if (!is_map_char(c))
	{
		printf("Error\nInvalid character in map: %c\n", c);
		exit_game();
	}
	else if (is_dir(c))
	{
		(*found)++;
		map->player.pos.x = i + 0.25;
		map->player.pos.y = j + 0.25;
		set_player_dir(&map->player, c);
	}
	else if (c == '2')
		map->game->text_info.door = 1;
}

void	find_player(t_map *map)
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
			find_player_helper(map, i, j, &found);
			j++;
		}
		i++;
	}
	if (found > 1 || found == 0)
	{
		printf("Error\nMap must contain exactly one player\n");
		exit_game();
	}
}

void	validate_map(t_map *map)
{
	find_player(map);
	if (!is_map_closed(map))
	{
		printf("Error\nMap is not surrounded by walls\n");
		exit_game();
	}
}
