/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validator_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:21:45 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/31 10:25:42 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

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

int	get_dir(char *line)
{
	if (!ft_strcmp(line, "NO"))
		return (NO);
	if (!ft_strcmp(line, "SO"))
		return (SO);
	if (!ft_strcmp(line, "WE"))
		return (WE);
	if (!ft_strcmp(line, "EA"))
		return (EA);
	return (-1);
}
