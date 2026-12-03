/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   buttons.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 17:55:01 by megi              #+#    #+#             */
/*   Updated: 2026/12/03 17:55:45 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

bool	press(int code, t_map *map)
{
	if (code == 65307)
		exit_cleanup(map, VALID, NULL);
    else if (code == 119)
        map->k_press.w = true;
    else if (code == 115)
        map->k_press.s = true;
    else if (code == 97)
        map->k_press.a = true;
    else if (code == 100)
        map->k_press.d = true;
    else if (code == 65361)
        map->k_press.left = true;
    else if (code == 65307)
        map->k_press.right = true;
	return (false);
}

