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

/*
** Largura do mapa = comprimento da linha MAIS LONGA. O subject permite
** mapas irregulares (linhas de tamanhos diferentes), então não exigimos
** um retângulo: as linhas mais curtas são completadas com espaços em
** copy_map(), e check_closed() é que garante que o mapa está fechado.
*/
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

/*
** Confirma que o mapa só contém os caracteres permitidos pelo subject
** (" 01NSEW"). O comprimento de cada linha não importa aqui.
*/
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

/*
** Copia o mapa (lista de linhas de texto) para o array final de int
** usado durante o jogo. Cada linha é preenchida até config->columns com
** espaços, o que mantém as colunas alinhadas em mapas irregulares (os
** espaços NÃO são removidos: eles são o "vazio" fora do labirinto).
** Devolve quantas células de spawn (N/S/E/W) foram encontradas -- o
** mapa só é válido se for exatamente 1.
*/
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

/*
** Diz se a célula (x,y) tem alguma "fuga": um dos 4 vizinhos está fora
** do mapa ou é um espaço (vazio). O índice i escolhe o vizinho:
** 0 = direita, 1 = esquerda, 2 = baixo, 3 = cima.
*/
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

/*
** Garante que o labirinto está cercado por paredes: TODA célula onde o
** jogador pode estar ('0' ou o spawn) precisa ter os 4 vizinhos dentro
** do mapa e diferentes de espaço. Como o movimento é aplicado em X e Y
** separadamente (ver move_camera), impedir vazamento nos 4 vizinhos
** basta para o jogador nunca escapar do labirinto.
*/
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
