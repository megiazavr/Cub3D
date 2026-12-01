/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_pos.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:18:01 by megi              #+#    #+#             */
/*   Updated: 2026/12/01 17:18:37 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

int startposition(t_map *map)
{
	map->mid_start_cell.pos_x = map->start.x + 0.5;
	map->mid_start_cell.pos_y = map->start.y + 0.5;
	if (map->player_dir == 'E')
		map->player_angel = 0;
	else if (map->player_dir == 'S')
		map->player_angel = M_PI / 2;
	else if (map->player_dir = 'W')
		map->player_angel = M_PI;
	else if (map->player_dir == 'N')
		map->player_angel = ((3 * M_PI) / 2);
    return (0);
}

