/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:45:54 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:45:55 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Lê a cor de um pixel (x,y) de uma textura já carregada.
** Fora dos limites da textura, devolve preto (0x0).
*/
int
	get_tex_color(t_tex *tex, t_pos *pos)
{
	if (pos->x >= 0 && pos->x < tex->width
		&& pos->y >= 0 && pos->y < tex->height)
	{
		return (*(int *)(tex->ptr
			+ (4 * tex->width * (int)pos->y)
			+ (4 * (int)pos->x)));
	}
	return (0x0);
}

/*
** Escreve um pixel diretamente no buffer da tela, se a posição
** estiver dentro dos limites da janela.
*/
void
	draw_pixel(t_window *w, t_pos *pos, int color)
{
	if (pos->x >= 0 && pos->x < w->size.x
		&& pos->y >= 0 && pos->y < w->size.y)
		*(int *)(w->screen.ptr
				+ (4 * (int)w->size.x * (int)pos->y)
				+ ((int)pos->x * 4)) = color;
}

/*
** Desenha uma linha vertical de 'length' pixels na coluna start->x,
** começando em start->y, com uma única cor. É o "pincel" básico usado
** para desenhar cada fatia de parede/chão/teto.
*/
int
	draw_vertical_line(t_window *window, t_pos *start, int length, int color)
{
	int		i;
	int		j;
	t_pos	pos;
	int		limit;

	if (start->x < 0 || start->x > window->size.x)
		return (1);
	pos.x = start->x;
	limit = (int)window->size.y;
	i = 0;
	j = start->y;
	while (i < length && j < limit)
	{
		pos.y = j;
		draw_pixel(window, &pos, color);
		i++;
		j++;
	}
	return (1);
}

/*
** Garante que p1/p2 fiquem dentro dos limites da janela, para
** draw_rectangle nunca escrever fora do buffer de pixels.
*/
static void
	restrain_pos(t_pos *pos, t_pos *size)
{
	if (pos->x < 0)
		pos->x = 0;
	if (pos->x > size->x)
		pos->x = size->x - 1;
	if (pos->y < 0)
		pos->y = 0;
	if (pos->y > size->y)
		pos->y = size->y - 1;
}

/*
** Preenche o retângulo entre p1 e p2 com uma cor sólida.
** Usado só para limpar a tela (preto) no início de cada frame.
*/
int
	draw_rectangle(t_window *window, t_pos *p1, t_pos *p2, int color)
{
	int		i;
	int		j;
	t_pos	pos;

	restrain_pos(p1, &window->size);
	restrain_pos(p2, &window->size);
	i = p1->y;
	while (i < p2->y)
	{
		pos.y = i;
		j = p1->x;
		while (j < p2->x)
		{
			pos.x = j++;
			draw_pixel(window, &pos, color);
		}
		i++;
	}
	return (1);
}
