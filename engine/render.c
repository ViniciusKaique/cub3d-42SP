/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:46:00 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:46:01 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Desenha a fatia vertical de parede correspondente a uma coluna de tela.
** Se a textura dessa direção não carregou, usa a cor de reserva
** (config->c) em vez de travar o programa.
*/
static void
	draw_wall(t_game *g, t_raysult *r)
{
	t_pos	p_tex;
	t_tex	*tex;
	t_pos	pixel;
	int		y;
	int		top;

	tex = &g->tex[r->direction];
	top = ft_max(0, g->window.half.y - (r->height / 2.));
	set_pos(&pixel, r->column, top);
	if (!tex->tex)
	{
		draw_vertical_line(&g->window, &pixel, r->height,
			g->config.c[r->direction]);
		return ;
	}
	init_draw_wall(tex, r, &p_tex);
	y = 0;
	while (y < r->height && top < g->window.size.y)
	{
		pixel.y = top;
		p_tex.y = (int)((pixel.y * 2 - g->window.size.y + r->height)
				* ((tex->height / 2.) / r->height));
		draw_pixel(&g->window, &pixel, get_tex_color(tex, &p_tex));
		y++;
		top++;
	}
}

/*
** Preenche o teto (acima da parede) e o chão (abaixo da parede) da
** coluna atual com as cores sólidas configuradas em F/C. A altura da
** parede (ray->height) já diz onde o teto termina e o chão começa.
*/
static void
	draw_sky_floor(t_game *game, t_raysult *ray)
{
	t_pos	start;
	int		top;
	int		bottom;

	top = ft_max(0, game->window.half.y - (ray->height / 2.));
	bottom = game->window.half.y + (ray->height / 2.);
	set_pos(&start, ray->column, 0);
	draw_vertical_line(&game->window, &start, top, game->config.c[TEX_SKY]);
	set_pos(&start, ray->column, bottom);
	draw_vertical_line(&game->window, &start,
		(int)game->window.size.y - bottom, game->config.c[TEX_FLOOR]);
}

/*
** Redesenha a tela inteira: limpa o fundo, depois lança um raio por
** coluna de pixels (raycasting), calcula a altura da parede vista
** naquela coluna, e desenha a parede + o teto/chão ao redor dela.
*/
void
	update_screen(t_game *game)
{
	t_window	*w;
	int			i;
	t_raysult	ray;
	t_pos		start;

	w = &game->window;
	set_pos(&start, 0, 0);
	draw_rectangle(w, &start, &w->size, 0x0);
	i = 0;
	while (i < w->size.x)
	{
		ray_cast(game, &ray, i);
		ray.height = fabs(w->size.y / ray.distance);
		draw_wall(game, &ray);
		if (ray.height < game->window.size.y)
			draw_sky_floor(game, &ray);
		i++;
	}
}

/*
** Carrega uma textura .xpm do caminho lido no .cub. Se 'path' for NULL
** (a linha NO/SO/WE/EA sempre define um caminho, então isso não deveria
** acontecer com um mapa válido), simplesmente não carrega nada.
*/
static int
	load_tex(t_window *window, t_tex *tex, char *path)
{
	if (!path)
		return (1);
	tex->path = path;
	tex->tex = mlx_xpm_file_to_image(window->ptr, path,
			&tex->width, &tex->height);
	if (!tex->tex)
		return (0);
	tex->ptr = mlx_get_data_addr(tex->tex, &tex->bpp,
			&tex->size_line, &tex->endian);
	return (1);
}

/*
** Carrega as 4 texturas de parede (Norte/Sul/Oeste/Leste) definidas
** no .cub. Se qualquer uma falhar ao carregar, retorna 0 (erro).
*/
int
	load_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < TEXTURES)
	{
		if (!load_tex(&game->window, &game->tex[i], game->config.tex_path[i]))
			return (0);
		i++;
	}
	return (1);
}
