/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buttons.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:55:01 by megi              #+#    #+#             */
/*   Updated: 2026/12/07 14:24:16 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

bool press_redcross(t_map *map)
{
    map->k_press.left_by_mouse = true;
    // exit_cleanup(map, VALID, NULL);
    return (false);
}

bool	press(int code, t_map *map)
{
    if (code == 65307)
        map->k_press.left = true;
    else if (code == 119)
        map->k_press.w = true;
    else if (code == 115)
        map->k_press.s = true;
    else if (code == 97)
        map->k_press.a = true;
    else if (code == 100)
        map->k_press.d = true;
    else if (code == 65361)
        map->k_press.leftarrow = true;
    else if (code == 65363)
        map->k_press.rightarrow = true;
	return (false);
}

bool leitgo(int code, t_map *map)
{
    if (code == 65307)
        map->k_press.left = false;
    else if (code == 119)
        map->k_press.w = false;
    else if (code == 115)
        map->k_press.s = false;
    else if (code == 97)
        map->k_press.a = false;
    else if (code == 100)
        map->k_press.d = false;
    else if (code == 65361)
        map->k_press.leftarrow = false;
    else if (code == 65363)
        map->k_press.rightarrow = false;
	return (true);
}