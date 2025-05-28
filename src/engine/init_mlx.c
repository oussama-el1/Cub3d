/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/23 10:34:34 by yslami            #+#    #+#             */
/*   Updated: 2025/05/28 18:08:00 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	init_mlx(t_data *data, t_map map)
{
	(void)map;
	data->mlx.mlx_ptr = mlx_init(WIDTH, HEIGHT, "Cub3D", 0);
	if (!data->mlx.mlx_ptr)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (0);
	}
	data->mlx.img = mlx_new_image(data->mlx.mlx_ptr, WIDTH, HEIGHT);
	if (!data->mlx.img)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (0);
	}
	if (mlx_image_to_window(data->mlx.mlx_ptr, data->mlx.img, 0, 0) == -1)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (0);
	}
	return (1);
}
