/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:46:06 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:46:06 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Cria a imagem (buffer de pixels) usada como "tela" para desenhar o
** frame antes de mandá-lo para a janela de uma vez (evita piscar).
*/
static int
	init_image(t_window *window, t_image *img)
{
	img->img = mlx_new_image(window->ptr, window->size.x, window->size.y);
	if (!img->img)
		return (0);
	img->ptr = mlx_get_data_addr(
			img->img, &img->bpp, &img->size_line, &img->endian);
	return (1);
}

/*
** Limita o tamanho da janela entre 848x480 e 1920x1080, e ajusta o
** campo de visão (fov) quando a proporção da tela não é 16:9.
*/
static void
	clamp_window_size(t_window *window, t_config *config)
{
	if (window->size.x > 1920)
		window->size.x = 1920;
	if (window->size.y > 1080)
		window->size.y = 1080;
	if (window->size.x < 848)
		window->size.x = 848;
	if (window->size.y < 480)
		window->size.y = 480;
	window->ratio = window->size.x / window->size.y;
	if (window->ratio < BEST_RATIO)
		config->fov = config->fov / ((BEST_RATIO / config->fov) / 2.5);
	else if (window->ratio > BEST_RATIO)
		config->fov = config->fov * ((config->fov / BEST_RATIO) * 2.5);
}

/*
** Cria a janela do jogo: define o tamanho pedido (já ajustado por
** clamp_window_size) e cria a imagem de desenho.
*/
int
	init_window(t_window *window, t_config *config)
{
	set_pos(&window->size, config->requested_width, config->requested_height);
	window->ptr = NULL;
	window->win = NULL;
	window->screen.img = NULL;
	clamp_window_size(window, config);
	window->ptr = mlx_init();
	if (!window->ptr)
		return (0);
	window->win = mlx_new_window(
			window->ptr, window->size.x, window->size.y, "cub3d");
	if (!window->win)
		return (0);
	set_pos(&window->half, window->size.x / 2, window->size.y / 2);
	if (!init_image(window, &window->screen))
		return (0);
	return (1);
}

/*
** Destrói a imagem e a janela da miniLibX (chamado ao encerrar o jogo).
*/
int
	clear_window(t_window *window)
{
	if (window->screen.img)
		mlx_destroy_image(window->ptr, window->screen.img);
	if (window->ptr && window->win)
		mlx_destroy_window(window->ptr, window->win);
	return (0);
}

/*
** Manda o frame já desenhado (window->screen.img) para a janela.
** Chamado uma vez por frame, depois que update_screen() termina de desenhar.
*/
void
	update_window(t_game *game)
{
	t_window	*w;

	w = &game->window;
	mlx_put_image_to_window(w->ptr, w->win, w->screen.img, 0, 0);
}
