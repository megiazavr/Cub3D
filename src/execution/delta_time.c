/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   delta_time.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 15:28:33 by megi              #+#    #+#             */
/*   Updated: 2026/12/20 16:22:18 by ncruz-ne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

double	get_time_in_sec(void)
{
	double			sec;
	struct timeval	tval;

	gettimeofday(&tval, NULL);
	sec = (double)tval.tv_sec + (double)tval.tv_usec / USEC_PER_SEC;
	return (sec);
}
