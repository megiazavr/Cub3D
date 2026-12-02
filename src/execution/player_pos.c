/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_pos.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:18:01 by megi              #+#    #+#             */
/*   Updated: 2026/12/02 15:30:41 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

int startposition(t_map *map)
{
	map->player.pos_x = map->player.start_x + 0.5;
	map->player.pos_y = map->player.start_y + 0.5;
	if (map->player.player_dir == 'E')
		map->player.player_angel = 0;
	else if (map->player.player_dir == 'S')
		map->player.player_angel = M_PI / 2;
	else if (map->player.player_dir == 'W')
		map->player.player_angel = M_PI;
	else if (map->player.player_dir == 'N')
		map->player.player_angel = ((3 * M_PI) / 2);
    return (0);
}


