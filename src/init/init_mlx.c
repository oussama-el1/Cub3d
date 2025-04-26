#include "../../includes/cub3d.h"

bool	init_mlx(t_game *game)
{
	game->mlx  = mlx_init(WIdTH, HEIGHT, "Cub3D", true);
	if (!game->mlx)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (false);
	}
	game->img = mlx_new_image(game->mlx, WIdTH, HEIGHT);
	if (!game->img || mlx_image_to_window(game->mlx, game->img, 0, 0) == -1)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (false);
	}
	mlx_loop(game->mlx);
	return (true);
}
