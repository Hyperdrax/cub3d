#include "cub3d.h"

/*
** Map coordinates: x grows to the right (east), y grows DOWN (south),
** because grid[0] is the top row. So "north" means dir_y = -1.
**
** The camera plane must point to the player's RIGHT, otherwise the
** image is mirrored. Facing north, right is east (+x), and so on.
*/
static void	set_direction(t_player *p, char c)
{
	p->dir_x = 0;
	p->dir_y = 0;
	p->plane_x = 0;
	p->plane_y = 0;
	if (c == 'N')
		p->dir_y = -1;
	else if (c == 'S')
		p->dir_y = 1;
	else if (c == 'E')
		p->dir_x = 1;
	else if (c == 'W')
		p->dir_x = -1;
	p->plane_x = -p->dir_y * FOV_PLANE;
	p->plane_y = p->dir_x * FOV_PLANE;
}

/*
** 2D rotation matrix:   x' = x*cos - y*sin
**                       y' = x*sin + y*cos
** Applied to BOTH dir and plane so they stay perpendicular and the
** FOV stays the same. Because y points down, a positive angle turns
** right (clockwise on the map).
*/
void	player_rotate(t_player *p, double angle)
{
	double	old_x;
	double	c;
	double	s;

	c = cos(angle);
	s = sin(angle);
	old_x = p->dir_x;
	p->dir_x = p->dir_x * c - p->dir_y * s;
	p->dir_y = old_x * s + p->dir_y * c;
	old_x = p->plane_x;
	p->plane_x = p->plane_x * c - p->plane_y * s;
	p->plane_y = old_x * s + p->plane_y * c;
}

static int	is_spawn(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

/*
** Find the spawn letter, place the player in the CENTER of that tile
** (+0.5), and replace the letter with '0' so it is just floor.
*/
int	player_init(t_player *player, t_map *map)
{
	int	x;
	int	y;

	y = 0;
	while (map->grid[y])
	{
		x = 0;
		while (map->grid[y][x])
		{
			if (is_spawn(map->grid[y][x]))
			{
				player->pos_x = x + 0.5;
				player->pos_y = y + 0.5;
				set_direction(player, map->grid[y][x]);
				map->grid[y][x] = '0';
				return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}
