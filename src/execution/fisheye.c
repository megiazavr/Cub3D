/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fisheye.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:07:50 by megi              #+#    #+#             */
/*   Updated: 2026/12/20 17:49:02 by ncruz-ne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

// TODO: where is this ft being called?
double	*fisheye_column_angle(void)
{
	static double	distortion[WIN_W];
	static int		ready;
	int				i;

	i = 0;
	if (!ready)
	{
		while (i < WIN_W)
		{
			distortion[i] = cos((i - (double)WIN_W / 2) * (66.0 * M_PI / 180));
			i++;
		}
		ready = 1;
	}
	return (distortion);
}

// int	*double(t_table *table)
// {
//
// 	return (t_map->);
// }