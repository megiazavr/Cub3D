/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_pos.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:18:01 by megi              #+#    #+#             */
/*   Updated: 2026/12/20 17:48:47 by ncruz-ne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

// TODO: where is this ft being called?
int	startposition(t_map *mid_of_the_cell)
{
	mid_of_the_cell->player.pos_x = mid_of_the_cell->player.start_x + 0.5;
	mid_of_the_cell->player.pos_y = mid_of_the_cell->player.start_y + 0.5;
	if (mid_of_the_cell->player.player_dir == 'E')
		mid_of_the_cell->player.player_angle = 0;
	else if (mid_of_the_cell->player.player_dir == 'S')
		mid_of_the_cell->player.player_angle = M_PI / 2;
	else if (mid_of_the_cell->player.player_dir == 'W')
		mid_of_the_cell->player.player_angle = M_PI;
	else if (mid_of_the_cell->player.player_dir == 'N')
		mid_of_the_cell->player.player_angle = ((3 * M_PI) / 2);
	return (0);
}

void	veer(t_map *map, double dir)
{
	map->player.player_angle += dir * VEERSPEED * map->dt.delta_time;
	map->player.player_angle = normalization(map->player.player_angle);
}

void	move(t_map *map, double dir)
{
	t_table	entry;

	entry = angle_to_index(map->player.player_angle);
	map->player.pos_x += entry.cos * dir * MOVESPEED * map->dt.delta_time;
	map->player.pos_y += entry.sin * dir * MOVESPEED * map->dt.delta_time;
}
