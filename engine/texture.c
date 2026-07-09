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
** Pré-calcula o seno/cosseno do ângulo de rotação da câmera, nos dois
** sentidos (esquerda/direita), para não repetir essas contas a cada
** tecla de rotação pressionada.
*/
static void
	calculate_cos_sin(double rotate_speed, double *cos_r, double *sin_r)
{
	cos_r[0] = cos(-rotate_speed);
	cos_r[1] = cos(rotate_speed);
	sin_r[0] = sin(-rotate_speed);
	sin_r[1] = sin(rotate_speed);
}

/*
** Monta as tabelas de pré-cálculo usadas pelo raycasting e pela rotação.
*/
void
	make_tables(t_game *game)
{
	calculate_camera_x(game->window.size.x, game->camera_x);
	calculate_cos_sin(game->config.rotate_speed, game->cos, game->sin);
}
