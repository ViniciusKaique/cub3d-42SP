/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:45:57 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:45:57 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Descobre qual das 4 texturas de parede usar: o lado atingido pelo
** raio (side) diz se a colisão foi num eixo Norte/Sul ou Leste/Oeste,
** e o sinal da direção do raio diz de qual dos dois lados.
*/
int
	wall_direction(t_raysult *ray)
{
	if (ray->side)
	{
		if (ray->ray_dir.y < 0)
			return (TEX_NORTH);
		return (TEX_SOUTH);
	}
	if (ray->ray_dir.x < 0)
		return (TEX_WEST);
	return (TEX_EAST);
}

/*
** Prepara o raio para o algoritmo DDA: posição inicial na grade do mapa,
** direção do raio (câmera + coluna atual do plano de projeção), distância
** delta (o quanto o raio percorre para cruzar uma célula inteira em X ou
** em Y) e o "passo" (step) e distância até a primeira borda de célula.
*/
void
	init_ray(t_raysult *r, t_camera *c, int column, double camera_x)
{
	double	step_y;

	r->column = column;
	set_pos(&r->map_pos, (int)c->pos.x, (int)c->pos.y);
	set_pos(&r->ray_dir, c->dir.x + c->plane.x * camera_x,
		c->dir.y + c->plane.y * camera_x);
	set_pos(&r->delta_dist, fabs(1. / r->ray_dir.x), fabs(1. / r->ray_dir.y));
	step_y = 1.;
	if (r->ray_dir.y < 0.)
		step_y = -1.;
	if (r->ray_dir.x < 0.)
	{
		set_pos(&r->step, -1., step_y);
		r->side_dist.x = (r->ray_pos.x - r->map_pos.x) * r->delta_dist.x;
	}
	else
	{
		set_pos(&r->step, 1., step_y);
		r->side_dist.x = (r->map_pos.x + 1. - r->ray_pos.x) * r->delta_dist.x;
	}
	if (r->ray_dir.y < 0.)
		r->side_dist.y = (r->ray_pos.y - r->map_pos.y) * r->delta_dist.y;
	else
		r->side_dist.y = (r->map_pos.y + 1. - r->ray_pos.y) * r->delta_dist.y;
}

/*
** Calcula a distância PERPENDICULAR (não a euclidiana) do jogador até a
** parede atingida. É essa distância perpendicular que evita o efeito
** "olho de peixe" (paredes curvadas nas bordas da tela).
*/
double
	ray_distance(t_game *game, t_raysult *ray)
{
	double	pos;

	if (ray->side)
	{
		pos = (ray->map_pos.y - game->camera.pos.y + (1. - ray->step.y) / 2.);
		return (fabs(pos / ray->ray_dir.y));
	}
	pos = (ray->map_pos.x - game->camera.pos.x + (1. - ray->step.x) / 2.);
	return (fabs(pos / ray->ray_dir.x));
}

/*
** Calcula em que ponto X da textura (0 até tex->width) a parede foi
** atingida, e corrige o espelhamento conforme o lado de onde se olha,
** para a textura não aparecer invertida.
*/
void
	init_draw_wall(t_tex *tex, t_raysult *ray, t_pos *p_tex)
{
	if (ray->side)
		ray->wall_x = ray->ray_pos.x
			+ ((ray->map_pos.y - ray->ray_pos.y
					+ (1. - ray->step.y) / 2.) / ray->ray_dir.y)
			* ray->ray_dir.x;
	else
		ray->wall_x = ray->ray_pos.y
			+ ((ray->map_pos.x - ray->ray_pos.x
					+ (1. - ray->step.x) / 2.) / ray->ray_dir.x)
			* ray->ray_dir.y;
	ray->wall_x -= floor(ray->wall_x);
	p_tex->x = (int)(ray->wall_x * tex->width);
	if (ray->side == 0 && ray->ray_dir.x > 0.)
		p_tex->x = tex->width - p_tex->x - 1.;
	else if (ray->side == 1 && ray->ray_dir.y < 0.)
		p_tex->x = tex->width - p_tex->x - 1.;
}
