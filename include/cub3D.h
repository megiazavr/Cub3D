/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 16:47:08 by megi              #+#    #+#             */
/*   Updated: 2026/12/20 18:50:59 by ncruz-ne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <math.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include "../libs/libft/libft.h"
# include "../libs/minilibx-linux/mlx.h"
# include "cub3D_err.h"

# ifndef M_PI
#  define M_PI 3.14159265358979323846
# endif

# define WIN_W 1280
# define WIN_H 960
# define TILE_W 64
# define TILE_H 32
# define ANGLE_AMOUNT 4096
# define VEERSPEED 0.3
# define MOVESPEED 0.05
# define USEC_PER_SEC 1000000.0
# define BG_COLOR 0x000000
# define PLAYER_COLOR 0xFFFFFF
# define PLAYER_SIZE 3

typedef enum e_monitor
{
	CONFIG,
	MAP
}	t_monitor;

typedef enum e_player
{
	N,
	S,
	W,
	E
}	t_player;

typedef enum e_map_ids
{
	NO,
	SO,
	WE,
	EA,
	F,
	C
}	t_map_ids;

typedef enum e_id_res
{
	DONE,
	PENDING,
	ERROR,
	TEXTURE,
	COLOR
}	t_id_res;

typedef struct s_keypress
{
	bool	w;
	bool	a;
	bool	d;
	bool	s;
	bool	leftarrow;
	bool	rightarrow;
	bool	left;
	bool	left_by_mouse;
}	t_keys;

typedef struct s_square
{
	int	y;
	int	x;
}	t_square;

typedef struct s_players_direction
{
	int		start_x;
	int		start_y;
	double	pos_x;
	double	pos_y;
	char	player_dir;
	double	player_angle;
}	t_pl_dir;

typedef struct s_mlx
{
	void	*mlx_ptr;
	void	*win_ptr;
}	t_mlx;

typedef struct s_dt
{
	double	last_time;
	double	delta_time;
}	t_dt;

typedef struct s_point
{
	long	x;
	long	y;
	long	z;
	double	c_x;
	double	c_y;
	double	iso_x;
	double	iso_y;
	long	screen_x;
	long	screen_y;
	int		colour;
}	t_point;

typedef struct s_img
{
	void	*img_ptr;
	char	*img_pxls_ptr;
	int		bits_per_pxl;
	int		line_len;
	int		endian;
}	t_img;


typedef struct s_win
{
	double	min_x;
	double	max_x;
	double	min_y;
	double	max_y;
	double	map_w;
	double	map_h;
	double	scale_x;
	double	scale_y;
	double	scale;
	double	offset_x;
	double	offset_y;
}	t_win;

/* Structure for the LUT's pre-calculated values */
typedef struct s_table
{
	double	angle;
	double	sin;
	double	cos;
	double	tan;
	double	ctg;
}	t_table;

typedef struct s_map
{
	t_pl_dir	player;
	t_mlx		mlx;
	t_dt		dt;
	t_point		**iso_grid;
	t_keys		k_press;
	t_img		image;
	t_square	pos;
	char		**matrix;
	char		*identifier[2];
	char		*column_line;
	char		*n_s_w_e_paths[4];
	char		*file;
	char		*read_line;
	int			rows_until_map;
	int			rows;
	int			columns;
	int			one_player_per_map;
	int			fd[4];
	int			rgb_f_c[2];
	int			file_fd;
	int			space;
	int			next_identifier;
}	t_map;

/* Parsing */
t_monitor	monitor(t_map *map);
void		matrix(t_map *map);
void		parse_map_config(t_map *map);
void		valid_color(t_map *map, t_map_ids id);
int			read_map(t_map *map, int y, int x, char *l);
void		flood_fill(t_map *map, int y, int x);
void		results(t_map *map, t_id_res res, bool *first_open);
void		parse_map(t_map *map, int i);
void		count_map_rows(t_map *map);
void		count_map_columns(t_map *map);
void		reopen(t_map *map);
char		*column_line(t_map *map);

/* Flags for parsing */
bool		empty_flag(char *l);
bool		space(t_map *map, char c);

/* Free functions */
void		free_str(char **str);
void		free_str_arr(char ***arr);
void		free_iso_grid(t_map *map);
void		exit_cleanup(t_map *map, t_err_type err, char *err_msg);

/* Angle stepping method's execution through LUT */
t_table		*lookuptable(void);
t_table		angle_to_index(double angle);
double		normalization(double angle);
double		gleam(t_map *map, int i);

/* Player's movements */
double		get_time_in_sec(void);
void		veer(t_map *map, double dir);
// void		frame(t_map *map); // NOTE: currently static
void		start_render(t_map *map);
void		move(t_map *map, double dir);
void		win_init(t_map *map, t_win *win);
int			close_win(t_map *map); // NOTE: where is this ft?
int			startposition(t_map *map);
bool		press(int code, t_map *map);
bool		press_redcross(t_map *map);
bool		letitgo(int code, t_map *map);
void		render(t_map *map);

double		*fisheye_column_angle(void);


// DELETE TESTER:
// void		rgb_print(t_map *map, t_map_ids id);
// void		print_matrix(t_map *map);

#endif