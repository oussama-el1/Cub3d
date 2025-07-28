/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_t.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:22:29 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/28 11:02:22 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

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

void	free_loaded_textures(t_game *data, int count, int door_count)
{
	if (door_count)
	{
		while (--door_count >= 0)
		{
			if (data->doors.assets && data->doors.assets[door_count])
				mlx_delete_texture(data->doors.assets[door_count]);
		}
		free(data->doors.assets);
		data->doors.assets = NULL;
	}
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

void	clear_gun_frames(t_game *game, int i)
{
	while (++i < FRAME_COUNT)
	{
		if (game->gun.frames[i])
			mlx_delete_image(game->mlx.mlx_ptr, game->gun.frames[i]);
	}
	free(game->gun.frames);
}
