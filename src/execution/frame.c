/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 13:14:19 by megi              #+#    #+#             */
/*   Updated: 2026/12/20 16:19:11 by ncruz-ne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

void	frame(t_map *map)
{
	map->dt.delta_time = get_time_in_sec() - map->dt.last_time;
	if (map->dt.delta_time > 0.05)
		map->dt.delta_time = 0.05;
	map->dt.last_time = get_time_in_sec();
	if (map->k_press.w)
		move(map, 1);
	if (map->k_press.s)
		move(map, -1);
	if (map->k_press.leftarrow)
		veer(map, -1);
	if (map->k_press.rightarrow)
		veer(map, 1);
	if (map->k_press.left || map->k_press.left_by_mouse)
		exit_cleanup(map, VALID, NULL);
	render(map);
}
