/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 23:08:05 by megi              #+#    #+#             */
/*   Updated: 2026/12/20 18:01:22 by ncruz-ne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

// TODO: separate free fts into their own file
void	free_str(char **str)
{
	if (str && *str)
	{
		free(*str);
		*str = NULL;
	}
}

void	free_arr(char ***arr)
{
	int	i;

	if (!arr || !*arr)
		return ;
	i = 0;
	while ((*arr)[i])
		free_str(&(*arr)[i++]);
	free(*arr);
	*arr = NULL;
}

static void	print_err_msg(t_err_type err, char *err_msg)
{
	ft_putendl_fd("Error", STDERR_FILENO);
	if (err == ERR_TEXTURE)
		ft_putendl_fd(ERR_TEXTURE_MSG, STDERR_FILENO);
	else if (err == ERR_MAP)
		ft_putendl_fd(ERR_MAP_MSG, STDERR_FILENO);
	if (err == ERR_PERR)
		perror(err_msg);
	else
		ft_putendl_fd(err_msg, STDERR_FILENO);
	return ;
}

static void	free_matrix(t_map *map)
{
	int	i;

	if (!map->matrix)
		return ;
	i = 0;
	while (i < map->rows)
		free_str(&map->matrix[i++]);
	free(map->matrix);
	map->matrix = NULL;
}

static void	free_iso_grid(t_map *map)
{
	int	i;

	if (!map->iso_grid)
		return ;
	i = 0;
	while (i < map->rows)
		free(map->iso_grid[i++]);
	free(map->iso_grid);
	map->iso_grid = NULL;
}

static void	close_fds(t_map *map)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (map->fd[i] >= 0)
			close(map->fd[i]);
		i++;
	}
	if (map->file_fd >= 0)
		close(map->file_fd);
}

void	exit_cleanup(t_map *map, t_err_type err, char *err_msg)
{
	int	i;

	if (err != VALID)
		print_err_msg(err, err_msg);
	free_str(&map->read_line);
	free_str(&map->file);
	free_str(&map->identifier[0]);
	free_str(&map->identifier[1]);
	i = 0;
	while (i < 4)
		free_str(&map->n_s_w_e_paths[i++]);
	free_matrix(map);
	free_iso_grid(map);
	close_fds(map);
	// free(map->lut);
	// free(map->fisheye);
	if (err != VALID)
		exit(EXIT_FAILURE);
	exit(EXIT_SUCCESS);
}