/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:46:12 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:46:13 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int
	map_width(t_str *map_buffer)
{
	int	max;
	int	len;

	max = 0;
	while (map_buffer)
	{
		len = ft_strlen(map_buffer->content);
		if (len > max)
			max = len;
		map_buffer = map_buffer->next;
	}
	return (max);
}

int
	check_valid(t_str *map_buffer)
{
	int	i;

	while (map_buffer)
	{
		i = 0;
		while (map_buffer->content[i])
		{
			if (!ft_in_set(map_buffer->content[i], VALID_MAP_CHARACTERS))
				return (0);
			i++;
		}
		map_buffer = map_buffer->next;
	}
	return (1);
}

int
	copy_map(t_config *config, t_str *map_buffer, int *map)
{
	int	i;
	int	j;
	int	len;
	int	has_camera;

	i = 0;
	has_camera = 0;
	while (map_buffer)
	{
		j = 0;
		len = ft_strlen(map_buffer->content);
		while (j < config->columns)
		{
			if (j < len)
				map[(i * config->columns) + j] = map_buffer->content[j];
			else
				map[(i * config->columns) + j] = ' ';
			if (ft_in_set(map[(i * config->columns) + j], DIRECTIONS))
				has_camera++;
			j++;
		}
		map_buffer = map_buffer->next;
		i++;
	}
	return (has_camera);
}

static int
	is_open_cell(t_config *config, int *map, int x, int y)
{
	int	i;
	int	nx;
	int	ny;

	i = 0;
	while (i < 4)
	{
		nx = x + (i == 0) - (i == 1);
		ny = y + (i == 2) - (i == 3);
		if (nx < 0 || ny < 0 || nx >= config->columns || ny >= config->rows)
			return (1);
		if (map[(ny * config->columns) + nx] == ' ')
			return (1);
		i++;
	}
	return (0);
}

int
	check_closed(t_config *config, int *map)
{
	int	x;
	int	y;

	y = 0;
	while (y < config->rows)
	{
		x = 0;
		while (x < config->columns)
		{
			if (ft_in_set(map[(y * config->columns) + x], WALKABLE)
				&& is_open_cell(config, map, x, y))
				return (0);
			x++;
		}
		y++;
	}
	return (1);
}
