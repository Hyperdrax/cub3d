#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <stdint.h>
# include <math.h>
# include "MLX42/MLX42.h"

/* ---------- window / camera settings ---------- */
# define WIDTH 1280
# define HEIGHT 720
/* length of the camera plane: 0.66 gives a ~66 degree field of view */
# define FOV_PLANE 0.66

/* ---------- movement ---------- */
/* tiles per second */
# define MOVE_SPEED 3.0
/* radians per second */
# define ROT_SPEED 2.5
/* minimum distance kept between player and walls, in tiles */
# define COLLISION_MARGIN 0.2

/* ---------- colors (MLX42 uses 0xRRGGBBAA) ---------- */
# define COLOR_CEIL 0x87CEEBFF
# define COLOR_FLOOR 0x555555FF
# define COLOR_NORTH 0xC0392BFF
# define COLOR_SOUTH 0x27AE60FF
# define COLOR_EAST 0x2980B9FF
# define COLOR_WEST 0xF1C40FFF

/* which face of a wall a ray hit -> later selects NO/SO/EA/WE texture */
typedef enum e_face
{
	FACE_NORTH,
	FACE_SOUTH,
	FACE_EAST,
	FACE_WEST
}	t_face;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
}	t_map;

/*
** pos     : position on the map, in grid units (1.0 == one tile)
** dir     : unit vector the player looks along
** plane   : camera plane, perpendicular to dir; its length sets the FOV
*/
typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
}	t_player;

/* everything we know about ONE ray (one screen column) */
typedef struct s_ray
{
	double	dir_x;
	double	dir_y;
	int		map_x;
	int		map_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_x;
	double	delta_y;
	int		step_x;
	int		step_y;
	int		side;
	double	perp_dist;
	t_face	face;
}	t_ray;

typedef struct s_game
{
	mlx_t		*mlx;
	mlx_image_t	*img;
	t_map		map;
	t_player	player;
}	t_game;

/* map.c */
int		map_load_static(t_map *map);
void	map_free(t_map *map);
int		map_is_wall(t_map *map, int x, int y);

/* player.c */
int		player_init(t_player *player, t_map *map);
void	player_rotate(t_player *p, double angle);

/* move.c */
void	player_update(t_game *game);

/* raycast.c */
void	ray_cast(t_game *game, int x, t_ray *ray);

/* render.c */
void	render_frame(t_game *game);

/* hooks.c */
void	on_key(mlx_key_data_t keydata, void *param);
void	on_loop(void *param);

/* utils.c */
char	*cub_strdup(const char *s);
int		cub_strlen(const char *s);
int		cub_error(const char *msg);

#endif
