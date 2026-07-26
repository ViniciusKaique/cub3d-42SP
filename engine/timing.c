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

/*
** Devolve quantos segundos passaram desde o frame anterior (delta time).
**
** É isso que torna a velocidade do jogador independente do framerate:
** antes, move_speed/rotate_speed eram somados UMA VEZ POR FRAME, então
** numa máquina rodando a 500 FPS o jogador andava ~55 células por
** segundo e a câmera dava ~8 voltas por segundo. Multiplicando pelo
** delta, "3 células por segundo" são 3 células por segundo em qualquer
** máquina, rápida ou lenta.
**
** 'last' começa em 0 para marcar a primeira chamada: nela o delta é 0
** (nada a mover ainda) e só guardamos o instante de referência.
*/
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
