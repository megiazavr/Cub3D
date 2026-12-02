/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_pos.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:18:01 by megi              #+#    #+#             */
/*   Updated: 2026/12/02 18:04:04 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

int startposition(t_map *mid_of_the_cell)
{
	mid_of_the_cell->player.pos_x = mid_of_the_cell->player.start_x + 0.5;
	mid_of_the_cell->player.pos_y = mid_of_the_cell->player.start_y + 0.5;
	if (mid_of_the_cell->player.player_dir == 'E')
		mid_of_the_cell->player.player_angel = 0;
	else if (mid_of_the_cell->player.player_dir == 'S')
		mid_of_the_cell->player.player_angel = M_PI / 2;
	else if (mid_of_the_cell->player.player_dir == 'W')
		mid_of_the_cell->player.player_angel = M_PI;
	else if (mid_of_the_cell->player.player_dir == 'N')
		mid_of_the_cell->player.player_angel = ((3 * M_PI) / 2);
    return (0);
}

void veer(t_map *map, double dir)
{
	map->player.player_angel += dir * VEER_SPEED * map->dt.delta_time;
	map->player.player_angel = normalizat7ion(map->player.player_angel);
}

void move(t_map *map, double dir)
{
	t_table entry;

	entry = angle_to_index(map->player.player_angel);
	map->player.pos_x += entry.cos * dir * MOVEMENT_SPEED * map->dt.delta_time;
	map->player.pos_y += entry.sin * dir * MOVEMENT_SPEED * map->dt.delta_time;
}
