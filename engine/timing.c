/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timing.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:46:06 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:46:06 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

double
	frame_delta(void)
{
	static double	last = 0.;
	struct timeval	tv;
	double			now;
	double			delta;

	gettimeofday(&tv, NULL);
	now = (double)tv.tv_sec + (double)tv.tv_usec / 1000000.;
	if (last == 0.)
		last = now;
	delta = now - last;
	last = now;
	if (delta > MAX_DELTA)
		delta = MAX_DELTA;
	return (delta);
}
