#include "cub3d.h"

/*
** STEP 1 - Build the ray for screen column x.
** camera_x goes from -1 (left edge) to +1 (right edge).
** ray direction = view direction + camera plane * camera_x
*/
static void	ray_init(t_ray *ray, t_player *p, int x)
{
	double	camera_x;

	camera_x = 2.0 * x / (double)WIDTH - 1.0;
	ray->dir_x = p->dir_x + p->plane_x * camera_x;
	ray->dir_y = p->dir_y + p->plane_y * camera_x;
	ray->map_x = (int)p->pos_x;
	ray->map_y = (int)p->pos_y;
	ray->delta_x = 1e30;
	ray->delta_y = 1e30;
	if (ray->dir_x != 0)
		ray->delta_x = fabs(1.0 / ray->dir_x);
	if (ray->dir_y != 0)
		ray->delta_y = fabs(1.0 / ray->dir_y);
}

/*
** STEP 2 - Which way do we step, and how far to the FIRST grid line?
** side_dist_* = distance along the ray from the player to the first
** vertical (x) / horizontal (y) grid line it crosses.
*/
static void	ray_set_step(t_ray *ray, t_player *p)
{
	ray->step_x = 1;
	ray->side_dist_x = (ray->map_x + 1.0 - p->pos_x) * ray->delta_x;
	if (ray->dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (p->pos_x - ray->map_x) * ray->delta_x;
	}
	ray->step_y = 1;
	ray->side_dist_y = (ray->map_y + 1.0 - p->pos_y) * ray->delta_y;
	if (ray->dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (p->pos_y - ray->map_y) * ray->delta_y;
	}
}

/*
** STEP 3 - DDA: always jump to whichever grid line is closer,
** until the square we land in is a wall.
** side 0 = we crossed a vertical line (hit an east/west face)
** side 1 = we crossed a horizontal line (hit a north/south face)
*/
static void	ray_dda(t_ray *ray, t_map *map)
{
	while (1)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (map_is_wall(map, ray->map_x, ray->map_y))
			return ;
	}
}

/*
** STEP 4 - Perpendicular distance (NOT the real Euclidean one, that
** would give a fisheye effect) and which face we hit.
** The last step overshot by one delta, so subtract it again.
** Face = direction the ray was travelling: a ray going north hits the
** wall we see when looking north -> NO texture.
*/
static void	ray_finish(t_ray *ray)
{
	if (ray->side == 0)
	{
		ray->perp_dist = ray->side_dist_x - ray->delta_x;
		ray->face = FACE_WEST;
		if (ray->dir_x > 0)
			ray->face = FACE_EAST;
	}
	else
	{
		ray->perp_dist = ray->side_dist_y - ray->delta_y;
		ray->face = FACE_NORTH;
		if (ray->dir_y > 0)
			ray->face = FACE_SOUTH;
	}
	if (ray->perp_dist < 1e-6)
		ray->perp_dist = 1e-6;
}

void	ray_cast(t_game *game, int x, t_ray *ray)
{
	ray_init(ray, &game->player, x);
	ray_set_step(ray, &game->player);
	ray_dda(ray, &game->map);
	ray_finish(ray);
}
