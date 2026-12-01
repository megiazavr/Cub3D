/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 18:04:50 by megi              #+#    #+#             */
/*   Updated: 2026/11/24 14:38:14 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

static int	close_win(t_map *map)
{
	exit_cleanup(map, VALID, NULL);
	return (0);
}

static int	key_press(int keycode, t_map *map)
{
	if (keycode == XK_Escape)
		exit_cleanup(map, VALID, NULL);
	return (0);
}

static t_map	init_map(void)
{
	t_map	map;
	int		i;

	i = 0;
	ft_bzero(&map, sizeof(map));
	map.file_fd = -1;
	while (i < 4)
	{
		map.fd[i] = -1;
		map.n_s_w_e_paths[i] = NULL;
		i++;
	}
	map.identifier[0] = NULL;
	map.identifier[1] = NULL;
	map.rgb_f_c[0] = -1;
	map.rgb_f_c[1] = -1;
	return (map);
}

int	main(int ac, char **av)
{
	t_map	map;
	int		len;
	void	*mlx_ptr;
	void	*win_ptr;

	map = init_map();
	if (ac != 2)
		exit_cleanup(&map, ERR_ARGS, ERR_NR_ARGS);
	map.file = ft_strtrim(av[1], " \f\n\r\t\v");
	len = ft_strlen(map.file);
	if (len < 4 || ft_strcmp(map.file + len - 4, ".cub") != 0)
		exit_cleanup(&map, ERR_ARGS, ERR_ARGS_FILE_MSG);
	printf("here1\n\n");
	monitor(&map);
	mlx_ptr = mlx_init();
	if (!mlx_ptr)
		exit_cleanup(&map, ERR_PERR, ERR_MLX_INIT_MSG);
	win_ptr = mlx_new_window(mlx_ptr, WIN_W, WIN_H, "cub3D");
	if (!win_ptr)
		exit_cleanup(&map, ERR_PERR, ERR_MLX_WIN_MSG);
	mlx_hook(win_ptr, DestroyNotify, StructureNotifyMask, close_win, &map);
	mlx_hook(win_ptr, KeyPress, KeyPressMask, key_press, &map);
	mlx_loop(mlx_ptr);
	printf("here100000\n\n");
	exit_cleanup(&map, VALID, NULL);
}
