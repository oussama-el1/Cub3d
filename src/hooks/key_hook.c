/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 11:47:02 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/16 18:07:15 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void key_hook(mlx_key_data_t keydata, void* param)
{
	t_game *game = (t_game *)param;

	if (keydata.action != MLX_PRESS && keydata.action != MLX_REPEAT)
		return;
	if (keydata.key == MLX_KEY_ESCAPE)
		mlx_close_window(game->mlx);
	else if (keydata.key == MLX_KEY_UP)
		game->map.p_y -= 5;
	else if (keydata.key == MLX_KEY_DOWN)
		game->map.p_y += 5;
	else if (keydata.key == MLX_KEY_LEFT)
		game->map.p_x -= 5;
	else if (keydata.key == MLX_KEY_RIGHT)
		game->map.p_x += 5;

	game->p_img->instances[0].x = game->map.p_x;
	game->p_img->instances[0].y = game->map.p_y;
}
