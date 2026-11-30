#include "cub3d.h"

/* ESC must close the window cleanly */
void	on_key(mlx_key_data_t keydata, void *param)
{
	t_game	*game;

	game = param;
	if (keydata.key == MLX_KEY_ESCAPE && keydata.action == MLX_PRESS)
		mlx_close_window(game->mlx);
}

/*
** Called by MLX42 once per frame: first update the player from the
** keys that are held down, then draw the new view.
*/
void	on_loop(void *param)
{
	t_game	*game;

	game = param;
	player_update(game);
	render_frame(game);
}
