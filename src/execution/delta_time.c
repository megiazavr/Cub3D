/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   delta_time.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:28:33 by megi              #+#    #+#             */
/*   Updated: 2026/12/02 15:31:38 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

double get_time_in_sec()
{
    double sec;
    struct timeval   tval;

    gettimeofday(&tval, NULL);
    sec = (double)tval.tv_sec + (double)tval.tv_usec / USEC_PER_SEC;
    return (sec);
}

double veer(t_map *map, double dir)
{
	map->player.player_angel += dir * VEER_SPEED * map->dt.delta_time;
	map->player.player_angel = normalization(map->player.player_angel);
}

double move_player(t_map *map, double dir)
{
	t_table entry;

	entry = angle_to_index(map->player.player_angel);
	map->player.pos_x += entry.cos * dir * MOVEMENT_SPEED * map->dt.delta_time;
	map->player.pos_y += entry.sin * dir * MOVEMENT_SPEED * map->dt.delta_time;
}

