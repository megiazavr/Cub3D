/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/21 21:38:02 by ncruz-ne          #+#    #+#             */
/*   Updated: 2026/12/20 16:37:56 by ncruz-ne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

int	read_map(t_map *map, int y, int x, char *l)
{
	l = map->read_line;
	map->space = 0;
	while (*l)
	{
		if (space(map, *l) == false)
		{
			if (*l == 'N' || *l == 'S' || *l == 'W' || *l == 'E')
			{
				map->space = 0;
				map->one_player_per_map++;
				if (map->one_player_per_map == 1)
				{
					map->player.player_dir = *l;
					map->player.start_y = y;
					map->player.start_x = x;
				}
			}
			else
				exit_cleanup(map, ERR_MAP, ERR_PLAYER_MSG);
		}
		l++;
		x++;
	}
	return (map->one_player_per_map);
}

//TEST FOR THE FLOOD FILL
// void	print_matrix(t_map *map)
// {
// 	int	y;
//
// 	y = 0;
// 	while (y < map->rows)
// 	{
// 		printf("%s\n", map->matrix[y]);
// 		y++;
// 	}
// 	printf("\n");
// }

static void	push(t_square *stack, int *top, int y, int x)
{
	stack[*top].y = y;
	stack[*top].x = x;
	(*top)++;
}

static void	check_cell(t_map *map, t_square cell, t_square *stack, int *top)
{
	if (cell.y < 0 || cell.y >= map->rows || cell.x < 0
		|| cell.x >= map->columns)
	{
		free(stack);
		exit_cleanup(map, ERR_MAP, ERR_MAP_NOT_CLOSED_MSG);
	}
	if (map->matrix[cell.y][cell.x] == '1'
		|| map->matrix[cell.y][cell.x] == 'v')
		return ;
	if (map->matrix[cell.y][cell.x] != '0')
	{
		free(stack);
		exit_cleanup(map, ERR_MAP, ERR_MAP_NOT_CLOSED_MSG);
	}
	map->matrix[cell.y][cell.x] = 'v';
	push(stack, top, cell.y + 1, cell.x);
	push(stack, top, cell.y - 1, cell.x);
	push(stack, top, cell.y, cell.x + 1);
	push(stack, top, cell.y, cell.x - 1);
}

void	flood_fill(t_map *map, int y, int x)
{
	t_square	*stack;
	int			top;

	stack = malloc(sizeof(t_square) * map->rows * map->columns * 4);
	if (!stack)
		exit_cleanup(map, ERR_PERR, ERR_MEM_MATRIX_MSG);
	top = 0;
	push(stack, &top, y, x);
	while (top > 0)
		check_cell(map, stack[--top], stack, &top);
	free(stack);
}

void	matrix(t_map *map)
{
	int	curr_row;

	curr_row = 0;
	map->matrix = ft_calloc(map->rows, sizeof(char *));
	if (!map->matrix)
		exit_cleanup(map, ERR_PERR, ERR_MEM_MATRIX_MSG);
	reopen(map);
	map->read_line = get_next_line(map->file_fd);
	while (map->read_line != NULL && curr_row < map->rows_until_map - 1)
	{
		free_str(&map->read_line);
		map->read_line = get_next_line(map->file_fd);
		curr_row++;
	}
	if (map->read_line != NULL)
		empty_flag(map->read_line);
	return ;
}
