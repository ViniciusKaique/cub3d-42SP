/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 16:25:00 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 16:25:00 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static void
	draw_wall_pixels(t_game *g, t_raysult *r, t_tex *tex, t_pos *p_tex)
{
	t_pos	pixel;
	int		y;

	set_pos(&pixel, r->column,
		ft_max(0, g->window.half.y - (r->height / 2.)));
	y = 0;
	while (y < r->height && pixel.y < g->window.size.y)
	{
		p_tex->y = (int)((pixel.y * 2 - g->window.size.y + r->height)
				* ((tex->height / 2.) / r->height));
		draw_pixel(&g->window, &pixel, get_tex_color(tex, p_tex));
		y++;
		pixel.y++;
	}
}

void
	draw_wall(t_game *g, t_raysult *r)
{
	t_tex	*tex;
	t_pos	pixel;
	t_pos	p_tex;

	tex = &g->tex[r->direction];
	if (!tex->tex)
	{
		set_pos(&pixel, r->column,
			ft_max(0, g->window.half.y - (r->height / 2.)));
		draw_vertical_line(&g->window, &pixel, r->height,
			g->config.c[r->direction]);
		return ;
	}
	init_draw_wall(tex, r, &p_tex);
	draw_wall_pixels(g, r, tex, &p_tex);
}
