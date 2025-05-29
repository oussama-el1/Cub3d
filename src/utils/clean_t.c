/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_t.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:22:29 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/29 17:01:22 by yslami           ###   ########.fr       */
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
		return;
	i = 0;
	while (i < max)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}
