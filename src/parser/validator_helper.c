/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validator_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:21:45 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/04/24 17:22:16 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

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
		len = ft_strlen(map->lines[i]);
		if (len < map->width)
		{
			if (!creat_padding(&temp, map->width - len))
				return (free(temp), false);
			new_line = ft_strjoin_and_free(map->lines[i], temp);
			if (!new_line)
				return (free(temp), false);
			map->lines[i] = new_line;
			free(temp);
		}
		i++;
	}
	return (true);
}
