/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   delta_time.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:28:33 by megi              #+#    #+#             */
/*   Updated: 2026/12/02 17:29:55 by megi             ###   ########.fr       */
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

void frame(t_map *map)
{
    map->dt.delta_time = get_time_in_sec() - map->dt.last_time;
    if (map->dt.delta_time > 0.05)
        map->dt.delta_time = 0.05;
    map->dt.last_time = get_time_in_sec();
}
