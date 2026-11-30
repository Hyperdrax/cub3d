#include "cub3d.h"

/*
** Returns +margin / -margin in the direction we move, so we test the
** tile a little IN FRONT of the player. This keeps the camera from
** touching the wall (which would make the wall fill the whole screen).
*/
static double	margin(double d)
{
	if (d > 0)
		return (COLLISION_MARGIN);
	if (d < 0)
		return (-COLLISION_MARGIN);
	return (0);
}

/*
** Test x and y SEPARATELY: if only the x move hits a wall, we still
** apply the y move. That is what makes you "slide" along walls
** instead of getting stuck when walking into them at an angle.
*/
static void	try_move(t_game *game, double dx, double dy)
{
	t_player	*p;
	int			check_x;
	int			check_y;

	p = &game->player;
	check_x = (int)(p->pos_x + dx + margin(dx));
	if (!map_is_wall(&game->map, check_x, (int)p->pos_y))
		p->pos_x += dx;
	check_y = (int)(p->pos_y + dy + margin(dy));
	if (!map_is_wall(&game->map, (int)p->pos_x, check_y))
		p->pos_y += dy;
}

/* +1 if `plus` is held, -1 if `minus` is held, 0 if both or none */
static int	key_axis(mlx_t *mlx, keys_t plus, keys_t minus)
{
	return (mlx_is_key_down(mlx, plus) - mlx_is_key_down(mlx, minus));
}

/*
** forward: W = +1, S = -1      strafe: D = +1 (right), A = -1 (left)
** Forward vector = dir.
** Right vector   = dir rotated 90 degrees = (-dir_y, dir_x)
** (same direction as the camera plane, but length 1 instead of 0.66).
** move = dir * forward + right * strafe
*/
static void	handle_movement(t_game *game, double step)
{
	t_player	*p;
	int			forward;
	int			strafe;
	double		dx;
	double		dy;

	p = &game->player;
	forward = key_axis(game->mlx, MLX_KEY_W, MLX_KEY_S);
	strafe = key_axis(game->mlx, MLX_KEY_D, MLX_KEY_A);
	if (forward == 0 && strafe == 0)
		return ;
	dx = (p->dir_x * forward - p->dir_y * strafe) * step;
	dy = (p->dir_y * forward + p->dir_x * strafe) * step;
	try_move(game, dx, dy);
}

/*
** delta_time = seconds since last frame. Multiplying by it makes speed
** "tiles per second" instead of "tiles per frame", so the game feels
** the same on a 30 fps and a 144 fps machine.
*/
void	player_update(t_game *game)
{
	double	dt;

	dt = game->mlx->delta_time;
	if (mlx_is_key_down(game->mlx, MLX_KEY_RIGHT))
		player_rotate(&game->player, ROT_SPEED * dt);
	if (mlx_is_key_down(game->mlx, MLX_KEY_LEFT))
		player_rotate(&game->player, -ROT_SPEED * dt);
	handle_movement(game, MOVE_SPEED * dt);
}
