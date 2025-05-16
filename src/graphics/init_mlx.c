#include "../../includes/cub3d.h"

bool	init_mlx(t_game *game)
{
	game->mlx  = mlx_init(WIDTH, HEIGHT, "Cub3D", true);
	if (!game->mlx)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (false);
	}
	game->img = mlx_new_image(game->mlx, WIDTH, HEIGHT);
	if (!game->img || mlx_image_to_window(game->mlx, game->img, 0, 0) == -1)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (false);
	}
	set_background(game);
	draw_2dMap(game);
	draw_player(game);
	mlx_key_hook(game->mlx, key_hook, game);
	return (true);
}
