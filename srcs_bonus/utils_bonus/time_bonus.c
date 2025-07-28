/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/31 16:41:01 by yslami            #+#    #+#             */
/*   Updated: 2025/07/28 10:06:14 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

void	check_bounds(t_game *data)
{
	if (data->text_info.tex_y >= data->text_info.tex_h)
		data->text_info.tex_y = data->text_info.tex_h - 1;
	if (data->text_info.tex_y < 0)
		data->text_info.tex_y = 0;
}

double	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec + tv.tv_usec / 1000000.0);
}

void	update_time(t_game *game)
{
	double	now;

	now = mlx_get_time();
	game->text_info.delta_time = now - game->text_info.start_time;
	game->text_info.start_time = now;
}

char	*ft_strjoin_three(const char *prefix, int num, const char *suffix)
{
	char	*mid;
	char	*tmp;
	char	*result;

	mid = ft_itoa(num);
	if (!mid)
		return (NULL);
	tmp = ft_strjoin(prefix, mid);
	if (!tmp)
		return (free(mid), NULL);
	result = ft_strjoin(tmp, suffix);
	free(mid);
	free(tmp);
	if (!result)
		return (NULL);
	return (result);
}
