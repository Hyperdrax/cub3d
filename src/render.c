#include "cub3d.h"

/*
** Placeholder for textures: one solid color per face.
** x-sides (east/west) are drawn darker so corners are readable.
** Later this function becomes "sample the texture of ray->face".
*/
static uint32_t	wall_color(t_ray *ray)
{
	uint32_t	color;

	color = COLOR_WEST;
	if (ray->face == FACE_NORTH)
		color = COLOR_NORTH;
	else if (ray->face == FACE_SOUTH)
		color = COLOR_SOUTH;
	else if (ray->face == FACE_EAST)
		color = COLOR_EAST;
	if (ray->side == 0)
		color = ((color >> 1) & 0x7F7F7F00) | 0xFF;
	return (color);
}

/*
** STEP 5 - Turn the distance into a vertical stripe.
** A wall 1 unit tall at distance d appears HEIGHT / d pixels tall.
** Above the wall: ceiling. Below: floor.
*/
static void	draw_column(t_game *game, int x, t_ray *ray)
{
	int			line_h;
	int			start;
	int			end;
	int			y;
	uint32_t	color;

	line_h = (int)(HEIGHT / ray->perp_dist);
	start = HEIGHT / 2 - line_h / 2;
	end = HEIGHT / 2 + line_h / 2;
	color = wall_color(ray);
	y = 0;
	while (y < HEIGHT)
	{
		if (y < start)
			mlx_put_pixel(game->img, x, y, COLOR_CEIL);
		else if (y <= end)
			mlx_put_pixel(game->img, x, y, color);
		else
			mlx_put_pixel(game->img, x, y, COLOR_FLOOR);
		y++;
	}
}

/* one ray per screen column, left to right */
void	render_frame(t_game *game)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WIDTH)
	{
		ray_cast(game, x, &ray);
		draw_column(game, x, &ray);
		x++;
	}
}
