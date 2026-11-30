#include "cub3d.h"

static int	game_init(t_game *game)
{
	game->map.grid = NULL;
	if (map_load_static(&game->map))
		return (cub_error("could not load map"));
	if (player_init(&game->player, &game->map))
		return (cub_error("no player spawn (N/S/E/W) in map"));
	game->mlx = mlx_init(WIDTH, HEIGHT, "cub3D", false);
	if (!game->mlx)
		return (cub_error("mlx_init failed"));
	game->img = mlx_new_image(game->mlx, WIDTH, HEIGHT);
	if (!game->img || mlx_image_to_window(game->mlx, game->img, 0, 0) < 0)
		return (cub_error("could not create image"));
	return (0);
}

static void	game_destroy(t_game *game)
{
	if (game->mlx)
		mlx_terminate(game->mlx);
	map_free(&game->map);
}

int	main(void)
{
	t_game	game;

	game.mlx = NULL;
	if (game_init(&game))
	{
		game_destroy(&game);
		return (1);
	}
	mlx_key_hook(game.mlx, on_key, &game);
	mlx_loop_hook(game.mlx, on_loop, &game);
	mlx_loop(game.mlx);
	game_destroy(&game);
	return (0);
}
