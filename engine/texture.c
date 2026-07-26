/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:46:03 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:46:03 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Devolve o maior valor entre 'a' e 'b'. Usado para não deixar a
** fatia de parede desenhada começar acima do topo da tela (ou seja,
** numa coordenada Y negativa).
*/
double
	ft_max(double a, double b)
{
	if (a > b)
		return (a);
	return (b);
}

/*
** Libera as texturas carregadas (chamado ao encerrar o jogo).
*/
void
	clear_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < TEXTURES)
	{
		if (game->tex[i].tex)
			mlx_destroy_image(game->window.ptr, game->tex[i].tex);
		game->tex[i].tex = NULL;
		game->tex[i].ptr = NULL;
		i++;
	}
}

/*
** Pré-calcula, para cada coluna de tela, a coordenada usada no plano de
** projeção (de -1.0 na borda esquerda a +1.0 na borda direita).
** Evita recalcular essa conta a cada frame para cada raio lançado.
*/
static void
	calculate_camera_x(double width, double *r)
{
	int	i;

	i = 0;
	while (i < width)
	{
		r[i] = ((2. * (double)i) / width) - 1.;
		i++;
	}
}

/*
** Monta as tabelas de pré-cálculo usadas pelo raycasting. O seno/cosseno
** da rotação não é pré-calculado aqui: como o ângulo agora depende do
** delta time do frame (ver rotate_camera), ele muda a cada frame e é
** calculado na hora -- duas chamadas de cos/sin por frame, contra uma
** por coluna de pixel no raycasting, então não pesa.
*/
void
	make_tables(t_game *game)
{
	calculate_camera_x(game->window.size.x, game->camera_x);
}
