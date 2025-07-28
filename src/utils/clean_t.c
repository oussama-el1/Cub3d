/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_t.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:22:29 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/28 09:21:52 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_texs(t_tex *texs)
{
	int	i;

	i = 0;
	while (i < DIR_N)
	{
		if (texs[i].path)
			free(texs[i].path);
		i++;
	}
	free(texs);
}

void	free_loaded_textures(t_game *data, int count)
{
	while (--count >= 0)
	{
		if (data->texs[count].tex)
			mlx_delete_texture(data->texs[count].tex);
		data->texs[count].tex = NULL;
	}
}

void	free_2dmap(void **arr, int max)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (i < max)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}
