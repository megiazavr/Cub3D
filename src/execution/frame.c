/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:14:19 by megi              #+#    #+#             */
/*   Updated: 2026/12/02 19:52:25 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

void frame(t_map *map)
{
    map->dt.delta_time = get_time_in_sec() - map->dt.last_time;
    if (map->dt.delta_time > 0.05)
        map->dt.delta_time = 0.05;
    map->dt.last_time = get_time_in_sec();
}

void start_render(t_map *map)
{
    map->mlx.mlx_ptr = mlx_init();
    map->dt.last_time = get_time_in_sec();
	if (!map->mlx.mlx_ptr)
		exit_cleanup(map, ERR_PERR, ERR_MLX_INIT_MSG);
	map->mlx.win_ptr = mlx_new_window(map->mlx.mlx_ptr, WIN_W, WIN_H, "cub3D");
	if (!map->mlx.win_ptr)
		exit_cleanup(map, ERR_PERR, ERR_MLX_WIN_MSG);
	mlx_hook(map->mlx.win_ptr, DestroyNotify, StructureNotifyMask, close_win, map);
	mlx_hook(map->mlx.win_ptr, KeyPress, KeyPressMask, key_press, map);
    mlx_loop_hook(map->mlx.mlx_ptr, frame, map);
    mlx_loop(map->mlx.mlx_ptr);
}

int	close_win(t_map *map)
{
	exit_cleanup(map, VALID, NULL);
	return (0);
}

int	key_press(int keycode, t_map *map)
{
	if (keycode == XK_Escape)
		exit_cleanup(map, VALID, NULL);
	return (0);
}
