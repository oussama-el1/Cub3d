/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validator_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:21:45 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 22:40:07 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	creat_padding(char **temp, int len)
{
	int	i;

	*temp = malloc(len + 1);
	if (!*temp)
		return (false);
	i = 0;
	while (i < len)
	{
		(*temp)[i] = ' ';
		i++;
	}
	(*temp)[i] = '\0';
	return (true);
}

bool	pad_map_lines(t_map *map)
{
	int		i;
	int		len;
	char	*temp;
	char	*new_line;

	temp = NULL;
	i = 0;
	while (i < map->height)
	{
		len = ft_strlen(map->map[i]);
		if (len < map->width)
		{
			if (!creat_padding(&temp, map->width - len))
				return (free(temp), false);
			new_line = ft_strjoin_and_free(map->map[i], temp);
			if (!new_line)
				return (free(temp), false);
			map->map[i] = new_line;
			free(temp);
		}
		i++;
	}
	return (true);
}

int	init_game(t_game *g)
{
	int	i;

	g->data.text_info.alloc = 0;
	g->map.alloc = 0;
	g->data.mlx.mlx_ptr = NULL;
	g->map.lines = NULL;
	g->map.map = NULL;
	g->data.config_count = 0;
	g->data.floor = (t_color){INVALID_COLOR, INVALID_COLOR, INVALID_COLOR};
	g->data.ceiling = (t_color){INVALID_COLOR, INVALID_COLOR, INVALID_COLOR};
	g->map.height = 0;
	g->map.width = 0;
	g->map.lines = NULL;
	g->data.texs = (t_tex *)malloc(4 * sizeof(t_tex));
	if (!g->data.texs)
		return (0);
	i = 0;
	while (i < 4)
		g->data.texs[i++].path = NULL;
	g->data.text_info.alloc |= ALLOC_TEXS;
	return (1);
}
