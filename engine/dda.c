/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 16:20:00 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 16:20:00 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Avança o raio para a próxima linha de grade: escolhe o eixo (X ou Y)
** cuja próxima linha está mais perto e avança só nesse eixo. Devolve
** 1 se o avanço foi no eixo Y (colisão "side"), 0 se foi no eixo X.
*/
static int
	step_ray(t_raysult *ray)
{
	int	next_side;

	next_side = (ray->side_dist.x < ray->side_dist.y);
	if (next_side)
	{
		ray->side_dist.x += ray->delta_dist.x;
		ray->map_pos.x += ray->step.x;
	}
	else
	{
		ray->side_dist.y += ray->delta_dist.y;
		ray->map_pos.y += ray->step.y;
	}
	return (!next_side);
}

/*
** Algoritmo DDA (Digital Differential Analysis): avança célula por
** célula no mapa (step_ray) até atingir algo que não seja pisável
** (parede '1' ou o vazio dos mapas irregulares) ou sair dos limites do
** mapa. No fim, calcula a distância e a direção da parede.
*/
void
	ray_cast(t_game *game, t_raysult *ray, int column)
{
	int	hit;

	copy_pos(&ray->ray_pos, &game->camera.pos);
	init_ray(ray, &game->camera, column, game->camera_x[column]);
	hit = 0;
	while (!hit)
	{
		ray->side = step_ray(ray);
		if (!in_map(ray->map_pos, &game->config))
		{
			if (!ray->side)
				ray->map_pos.x -= ray->step.x;
			else
				ray->map_pos.y -= ray->step.y;
			hit = 1;
		}
		else if (!ft_in_set(map_at(ray->map_pos, &game->config), WALKABLE))
			hit = 1;
	}
	ray->distance = ray_distance(game, ray);
	ray->direction = wall_direction(ray);
}
