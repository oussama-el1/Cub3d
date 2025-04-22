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
	int	found = 0;

	for (int i = 0; i < map->height; i++)
	{
		for (int j = 0; j < map->width; j++)
		{
			char c = map->lines[i][j];
			if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
			{
				if (found)
					return (false);
				map->p_x = j;
				map->p_y = i;
				map->p_dir = c;
				found = 1;
			}
		}
	}
	return (found);
}

// bool	is_map_closed(t_map *map)
// {

// }

bool	validate_map(t_map *map)
{
	if (!find_player(map))
	{
		printf("Error\nMap must contain exactly one player\n");
		return (false);
	}
	// if (!is_map_closed(map))
	// {
	// 	printf("Error\nMap is not closed by walls\n");
	// 	return (false);
	// }
	return (true);
}
