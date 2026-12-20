/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frees.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 18:05:19 by ncruz-ne          #+#    #+#             */
/*   Updated: 2026/12/20 18:08:20 by ncruz-ne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3D.h"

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
