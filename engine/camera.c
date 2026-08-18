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

void
	find_start_angle(t_config *config, t_camera *camera)
{
	int	key;

	key = map_at(camera->pos, config);
	if (key == 'N')
		set_pos(&camera->dir, 0., -1.);
	else if (key == 'E')
		set_pos(&camera->dir, 1., 0.);
	else if (key == 'S')
		set_pos(&camera->dir, 0., 1.);
	else if (key == 'W')
		set_pos(&camera->dir, -1., 0.);
	set_pos(&camera->x_dir, camera->dir.y, -camera->dir.x);
	set_pos(&camera->plane, -config->fov * camera->x_dir.x,
		-config->fov * camera->x_dir.y);
	config->map[(int)floor(camera->pos.y) * config->columns
		+ (int)floor(camera->pos.x)] = '0';
}

int
	move_camera(t_game *game, int direction)
{
	t_camera	*c;
	t_pos		n_pos;
	double		speed;

	c = &game->camera;
	speed = game->config.move_speed * game->delta;
	if (direction)
		speed = -speed;
	copy_pos(&n_pos, &c->pos);
	n_pos.x += c->dir.x * speed;
	if (in_map(n_pos, &game->config)
		&& ft_in_set(map_at(n_pos, &game->config), WALKABLE))
		copy_pos(&c->pos, &n_pos);
	copy_pos(&n_pos, &c->pos);
	n_pos.y += c->dir.y * speed;
	if (in_map(n_pos, &game->config)
		&& ft_in_set(map_at(n_pos, &game->config), WALKABLE))
		copy_pos(&c->pos, &n_pos);
	return (1);
}

int
	move_perp_camera(t_game *game, int direction)
{
	t_camera	*c;
	t_pos		n_pos;
	double		speed;

	c = &game->camera;
	speed = game->config.move_speed * game->delta;
	if (direction)
		speed = -speed;
	copy_pos(&n_pos, &c->pos);
	n_pos.x += c->x_dir.x * speed + 0.00001;
	if (in_map(n_pos, &game->config)
		&& ft_in_set(map_at(n_pos, &game->config), WALKABLE))
		copy_pos(&c->pos, &n_pos);
	copy_pos(&n_pos, &c->pos);
	n_pos.y += c->x_dir.y * speed + 0.00001;
	if (in_map(n_pos, &game->config)
		&& ft_in_set(map_at(n_pos, &game->config), WALKABLE))
		copy_pos(&c->pos, &n_pos);
	return (1);
}

int
	rotate_camera(t_game *game, int dir)
{
	t_camera	*c;
	t_pos		old;
	double		cs;
	double		sn;

	c = &game->camera;
	cs = cos(game->config.rotate_speed * game->delta);
	sn = sin(game->config.rotate_speed * game->delta);
	if (!dir)
		sn = -sn;
	copy_pos(&old, &c->dir);
	c->dir.x = (c->dir.x * cs) - (c->dir.y * sn);
	c->dir.y = (old.x * sn) + (c->dir.y * cs);
	copy_pos(&old, &c->plane);
	c->plane.x = (c->plane.x * cs) - (c->plane.y * sn);
	c->plane.y = (old.x * sn) + (c->plane.y * cs);
	copy_pos(&old, &c->x_dir);
	c->x_dir.x = (c->x_dir.x * cs) - (c->x_dir.y * sn);
	c->x_dir.y = (old.x * sn) + (c->x_dir.y * cs);
	return (1);
}
