/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fisheye.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: megi <megi@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:07:50 by megi              #+#    #+#             */
/*   Updated: 2026/12/02 14:48:08 by megi             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

double *fisheye_column_angel(void)
{
	static double distrotion[WIN_W];
	static int ready;
	int i;

	i = 0;
	if (!ready)
	{
		while (i < WIN_W)
		{
			distrotion[i] = cos((i - WIN_W / 2) * (66.0 * M_PI / 180));
			i++;
		}
		ready = 1;
	}
	return (distrotion);
}

// int	*double(t_table *table)
// {
	
// 	return (t_map->);
// }