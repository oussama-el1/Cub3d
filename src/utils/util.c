/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 18:57:01 by yslami            #+#    #+#             */
/*   Updated: 2025/05/28 19:21:26 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int char_to_int_arr(t_map *map, t_data *data);
static int alloc_formap(t_map *map, t_data *data);

bool	is_color_set(t_color color)
{
	return !(color.r == 255 && color.g == 255 && color.b == 255);
}

uint32_t	get_rgba(t_color color)
{
	return ((color.r << 24) | (color.g << 16) | color.b << 8 | 255);
}

int	inherit_from_map(t_map *map, t_data *data)
{
	data->pl = map->player;
	if (!char_to_int_arr(map, data))
		return (0);
	return (1);
}

static int	alloc_formap(t_map *map, t_data *data)
{
	int	i;

	i = 0;
	data->map_arr = malloc(sizeof(int *) * map->height);
	if (!data->map_arr)
		return (0);
	while (i < map->height)
	{
		data->map_arr[i] = malloc(sizeof(int) * map->width);
		if (!data->map_arr[i])
			return (0);
		i++;
	}
	return (1);
}

static int char_to_int_arr(t_map *map, t_data *data)
{
	int	i;
	int	j;

	if (!alloc_formap(map, data))
		return (0);
	j = 0;
	while (j < map->height)
	{
		i = 0;
		while (map->map[j][i])
		{
			if (map->map[j][i] == '0' || map->map[j][i] == '1')
				data->map_arr[j][i] = map->map[j][i] - '0';
			else
				data->map_arr[j][i] = -1;
			i++;
		}
		j++;
	}
	return (1);
}
