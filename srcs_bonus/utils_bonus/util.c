/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 18:57:01 by yslami            #+#    #+#             */
/*   Updated: 2025/07/28 11:04:20 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void	char_to_int_arr(t_game *data);
static void	alloc_formap(t_game *data);

bool	is_color_set(t_color color)
{
	return (!(color.r == INVALID_COLOR && color.g == INVALID_COLOR
			&& color.b == INVALID_COLOR && color.a == INVALID_COLOR));
}

uint32_t	get_rgba(t_color color)
{
	return ((color.r << 24) | (color.g << 16) | color.b << 8 | 255);
}

void	inherit_from_map(t_game *data)
{
	data->pl = data->map.player;
	char_to_int_arr(data);
}

static void	alloc_formap(t_game *data)
{
	int	i;

	i = 0;
	data->map_arr = malloc(sizeof(int *) * data->map.height);
	if (!data->map_arr)
		exit_game();
	while (i < data->map.height)
	{
		data->map_arr[i] = malloc(sizeof(int) * data->map.width);
		if (!data->map_arr[i])
			(free_2dmap((void **)data->map_arr, i), exit_game());
		i++;
	}
	data->text_info.alloc |= ALLOC_MAP_ARR;
}

static void	char_to_int_arr(t_game *data)
{
	int	i;
	int	j;

	alloc_formap(data);
	j = 0;
	while (j < data->map.height)
	{
		i = 0;
		while (data->map.map[j][i])
		{
			if (data->map.map[j][i] == '0' || data->map.map[j][i] == '1'
				|| data->map.map[j][i] == '2')
				data->map_arr[j][i] = data->map.map[j][i] - '0';
			else
				data->map_arr[j][i] = -1;
			i++;
		}
		j++;
	}
}
