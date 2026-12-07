/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lut.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 15:05:48 by megi              #+#    #+#             */
/*   Updated: 2026/12/07 13:01:56 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

t_table	*lookuptable(void)
{
	static t_table	table[ANGLE_AMOUNT];
	static int		ready;
	int				i;

	if (!ready)
	{
		i = 0;
		while (i < ANGLE_AMOUNT)
		{
			table[i].angle = i * (2 * M_PI / ANGLE_AMOUNT);
			table[i].cos = cos(table[i].angle);
			table[i].sin = sin(table[i].angle);
			table[i].tan = tan(table[i].angle);
			table[i].ctg = cos(table[i].angle) / sin(table[i].angle);
			i++;
		}
		ready = 1;
	}
	return (table);
}

double normalization(double angle)
{
	angle = fmod(angle, 2 * M_PI);
	if (angle < 0)
		angle = angle + (2 * M_PI);
    return (angle);
}

t_table angle_to_index(double angle)
{
	int integer_idx;
	double fractional_idx;
	t_table *table;

	angle = normalization(angle);
    fractional_idx = angle / (2 * M_PI / ANGLE_AMOUNT);
	integer_idx = round(fractional_idx);
	if (integer_idx == ANGLE_AMOUNT)
		integer_idx = 0;
	table = lookuptable();
	return (table[integer_idx]);
}

double gleam(t_map *map, int i)
{
	return (map->player.player_angel - ((66.0 * M_PI / 180) / 2)
		+ i	* ((66.0 * M_PI / 180) / WIN_W));
}

// double cross_y()
// {
// 	t_table *table;
// 	int index;
// 	double step_y;

// 	if (table[index].cos > 0)
// 		x = floor();
// 	step_y = table[index].tan += 1;
// 	while(map->)
// }
