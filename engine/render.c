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
