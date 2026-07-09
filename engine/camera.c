/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:45:52 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:45:52 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Varre o mapa célula por célula procurando o caractere de spawn
** (N/S/E/W) e guarda essa posição (centralizada no meio da célula,
** por isso o "+ .5" no final) como ponto inicial da câmera.
*/
void
	find_start_pos(t_config *config, t_camera *camera)
{
	int	stop;

	stop = 0;
	camera->pos.y = 0;
	while (!stop && camera->pos.y < config->rows)
	{
		camera->pos.x = 0;
		while (!stop && camera->pos.x < config->columns)
		{
			if (ft_in_set(map_at(camera->pos, config), DIRECTIONS))
			{
				stop = 1;
				break ;
			}
			(camera->pos.x)++;
		}
		if (!stop)
			(camera->pos.y)++;
	}
	camera->pos.x += .5;
	camera->pos.y += .5;
}

/*
** Define a direção inicial da câmera (dir) e o plano de câmera (plane,
** usado para abrir o campo de visão) de acordo com a letra de spawn
** encontrada (N/S/E/W). Depois apaga essa letra do mapa (vira '0',
** célula livre), já que ela só servia para indicar o ponto de partida.
*/
void
	find_start_angle(t_config *config, t_camera *camera)
{
	int	key;

	key = map_at(camera->pos, config);
	if (key == 'N')
	{
		set_pos(&camera->dir, 0., -1.);
		set_pos(&camera->plane, config->fov, 0.);
	}
	else if (key == 'E')
	{
		set_pos(&camera->dir, 1., 0.);
		set_pos(&camera->plane, 0., config->fov);
	}
	else if (key == 'S')
	{
		set_pos(&camera->dir, 0., 1.);
		set_pos(&camera->plane, -config->fov, 0.);
	}
	else if (key == 'W')
	{
		set_pos(&camera->dir, -1., 0.);
		set_pos(&camera->plane, 0., -config->fov);
	}
	set_pos(&camera->x_dir, camera->dir.y, -camera->dir.x);
	config->map[(int)floor(camera->pos.y) * config->columns
		+ (int)floor(camera->pos.x)] = '0';
}

/*
** Move a câmera para frente (direction == 0) ou para trás (direction == 1)
** na direção que ela está olhando (c->dir). Move X e Y em separado, e só
** aplica cada um se a célula de destino existir e não for parede ('1'),
** permitindo "deslizar" ao longo de uma parede em vez de travar de vez.
*/
int
	move_camera(t_game *game, int direction)
{
	t_camera	*c;
	t_pos		n_pos;
	double		speed;

	c = &game->camera;
	speed = game->config.move_speed;
	if (direction)
		speed = -speed;
	copy_pos(&n_pos, &c->pos);
	n_pos.x += c->dir.x * speed;
	if (in_map(n_pos, &game->config) && map_at(n_pos, &game->config) != '1')
		copy_pos(&c->pos, &n_pos);
	copy_pos(&n_pos, &c->pos);
	n_pos.y += c->dir.y * speed;
	if (in_map(n_pos, &game->config) && map_at(n_pos, &game->config) != '1')
		copy_pos(&c->pos, &n_pos);
	return (1);
}

/*
** Move a câmera lateralmente (strafe), usando o vetor perpendicular
** à direção do olhar (x_dir) em vez do próprio dir. Mesma lógica de
** colisão de move_camera(). O "+ 0.00001" evita ficar exatamente em
** cima de uma linha da grade, caso que faria floor() arredondar para
** a célula errada.
*/
int
	move_perp_camera(t_game *game, int direction)
{
	t_camera	*c;
	t_pos		n_pos;
	double		speed;

	c = &game->camera;
	speed = game->config.move_speed;
	if (direction)
		speed = -speed;
	copy_pos(&n_pos, &c->pos);
	n_pos.x += c->x_dir.x * speed + 0.00001;
	if (in_map(n_pos, &game->config) && map_at(n_pos, &game->config) != '1')
		copy_pos(&c->pos, &n_pos);
	copy_pos(&n_pos, &c->pos);
	n_pos.y += c->x_dir.y * speed + 0.00001;
	if (in_map(n_pos, &game->config) && map_at(n_pos, &game->config) != '1')
		copy_pos(&c->pos, &n_pos);
	return (1);
}

/*
** Gira os três vetores da câmera (direção, plano e direção lateral)
** usando uma rotação 2D pré-calculada (game->cos/game->sin, ver
** make_tables): dir==0 gira para a esquerda, dir==1 para a direita.
*/
int
	rotate_camera(t_game *game, int dir)
{
	t_camera	*c;
	t_pos		old;

	c = &game->camera;
	copy_pos(&old, &c->dir);
	c->dir.x = (c->dir.x * game->cos[dir]) - (c->dir.y * game->sin[dir]);
	c->dir.y = (old.x * game->sin[dir]) + (c->dir.y * game->cos[dir]);
	copy_pos(&old, &c->plane);
	c->plane.x = (c->plane.x * game->cos[dir]) - (c->plane.y * game->sin[dir]);
	c->plane.y = (old.x * game->sin[dir]) + (c->plane.y * game->cos[dir]);
	copy_pos(&old, &c->x_dir);
	c->x_dir.x = (c->x_dir.x * game->cos[dir]) - (c->x_dir.y * game->sin[dir]);
	c->x_dir.y = (old.x * game->sin[dir]) + (c->x_dir.y * game->cos[dir]);
	return (1);
}
