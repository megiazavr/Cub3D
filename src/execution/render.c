/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:23:04 by megi              #+#    #+#             */
/*   Updated: 2026/12/20 16:43:34 by ncruz-ne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

static int	*adr(t_map *map, int x, int y)
{
	return ((int *)(map->image.img_pxls_ptr
		+ (y * map->image.line_len + x * (map->image.bits_per_pxl / 8))));
}

static void	draw_player(t_map *map)
{
	int	px;
	int	py;
	int	i;
	int	j;

	px = (int)(map->player.pos_x * TILE_W);
	py = (int)(map->player.pos_y * TILE_H);
	j = -PLAYER_SIZE;
	while (j <= PLAYER_SIZE)
	{
		i = -PLAYER_SIZE;
		while (i <= PLAYER_SIZE)
		{
			if (px + i >= 0 && px + i < WIN_W && py + j >= 0 && py + j < WIN_H)
				*(adr(map, px + i, py + j)) = PLAYER_COLOR;
			i++;
		}
		j++;
	}
}

static void	clear_image(t_map *map, int color)
{
	int	x;
	int	y;

	y = 0;
	while (y < WIN_H)
	{
		x = 0;
		while (x < WIN_W)
		{
			*(adr(map, x, y)) = color;
			x++;
		}
		y++;
	}
}

void	render(t_map *map)
{
	clear_image(map, BG_COLOR);
	draw_player(map);
	mlx_put_image_to_window(map->mlx.mlx_ptr, map->mlx.win_ptr,
		map->image.img_ptr, 0, 0);
}

void	start_render(t_map *map)
{
	map->mlx.mlx_ptr = mlx_init();
	map->dt.last_time = get_time_in_sec();
	if (!map->mlx.mlx_ptr)
		exit_cleanup(map, ERR_PERR, ERR_MLX_INIT_MSG);
	map->mlx.win_ptr = mlx_new_window(map->mlx.mlx_ptr, WIN_W, WIN_H, "cub3D");
	if (!map->mlx.win_ptr)
		exit_cleanup(map, ERR_PERR, ERR_MLX_WIN_MSG);
	map->image.img_ptr = mlx_new_image(map->mlx.mlx_ptr, WIN_W, WIN_H);
	if (!map->image.img_ptr)
		exit_cleanup(map, ERR_PERR, ERR_MLX_IMG_MSG);
	map->image.img_pxls_ptr = mlx_get_data_addr(map->image.img_ptr,
			&map->image.bits_per_pxl, &map->image.line_len, &map->image.endian);
	mlx_hook(map->mlx.win_ptr, KeyPress, KeyPressMask, (int (*)())press, map);
	mlx_hook(map->mlx.win_ptr, KeyRelease, KeyReleaseMask,
		(int (*)())letitgo, map);
	mlx_hook(map->mlx.win_ptr, DestroyNotify, StructureNotifyMask,
		(int (*)())press_redcross, map);
	mlx_loop_hook(map->mlx.mlx_ptr, (int (*)())frame, map);
	mlx_loop(map->mlx.mlx_ptr);
}
