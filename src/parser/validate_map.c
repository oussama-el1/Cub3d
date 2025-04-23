# include "../../includes/cub3d.h" 

bool	validate_map(t_map *map);
bool	is_map_char(char c);
bool	is_map_closed(t_map *map);
bool	find_player(t_map *map);

bool	is_map_char(char c)
{
	return (c == '0' || c == '1' || c == 'N'
		|| c == 'S' || c == 'E' || c == 'W' || c == ' ');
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
			if (!is_map_char(map->lines[i][j]))
			{
				printf("Error\nInvalid character in map: %c\n", map->lines[i][j]);
				return (false);
			}
			else if (map->lines[i][j] == 'N' || map->lines[i][j] == 'S'
				|| map->lines[i][j] == 'E' || map->lines[i][j] == 'W')
			{
				found++;
				map->p_x = j;
				map->p_y = i;
				map->p_dir = map->lines[i][j];
			}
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

// bool	is_map_closed(t_map *map)
// {

// }

bool	validate_map(t_map *map)
{
	if (!find_player(map))
		return (false);
	// if (!is_map_closed(map))
	// {
	// 	printf("Error\nMap is not closed by walls\n");
	// 	return (false);
	// }
	return (true);
}
