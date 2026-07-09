/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:46:16 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:46:16 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Devolve o caractere do mapa na célula correspondente a 'pos'
** (arredondada para baixo com floor). Não faz checagem de limites:
** use in_map() antes, se a posição puder estar fora do mapa.
*/
int
	map_at(t_pos pos, t_config *config)
{
	int	x;
	int	y;

	x = (int)floor(pos.x);
	y = (int)floor(pos.y);
	return (config->map[(y * config->columns) + x]);
}

/*
** Verifica se a célula correspondente a 'pos' (arredondada para
** baixo) existe dentro do grid do mapa (colunas x linhas).
*/
int
	in_map(t_pos pos, t_config *config)
{
	int	x;
	int	y;

	x = (int)floor(pos.x);
	y = (int)floor(pos.y);
	return (x >= 0 && y >= 0 && x < config->columns && y < config->rows);
}

/*
** Confirma que os 6 elementos obrigatórios do .cub (NO, SO, WE, EA, F, C)
** apareceram no arquivo. Sem isso, um .cub que "esqueça" um deles passaria
** despercebido e o jogo usaria uma cor/textura padrão em vez de dar erro.
*/
static int
	has_all_elements(t_config *config)
{
	int	i;

	i = 0;
	while (i <= C_C)
	{
		if (!config->set[i])
			return (0);
		i++;
	}
	return (1);
}

/*
** Valida o mapa (bordas fechadas, caracteres válidos, exatamente um
** ponto de spawn) e, se tudo estiver certo, aloca e preenche
** config->map com o resultado final.
*/
static int
	parse_map(t_config *config, t_str *map_buffer)
{
	int	*map;

	map = NULL;
	config->columns = check_top_bottom_borders(map_buffer);
	config->rows = check_left_right_borders(map_buffer);
	if (config->columns <= 2 || config->rows <= 2
		|| !check_valid(config, map_buffer))
		return (0);
	map = (int *)malloc(sizeof(*map) * (config->rows * config->columns));
	if (!map)
		return (0);
	if (copy_map(config, map_buffer, map) != 1)
	{
		free(map);
		return (0);
	}
	config->map = map;
	return (1);
}

/*
** Abre o arquivo .cub, lê linha por linha com get_next_line e delega
** cada linha para parse_line(). No fim, confirma que todos os elementos
** obrigatórios apareceram e que o mapa em si é válido.
*/
int
	parse_config(t_config *config, char const *conf_path)
{
	int		c_fd;
	char	*line;
	int		r;
	t_str	*map_buffer;

	if (!ft_endwith(conf_path, ".cub"))
		return (0);
	c_fd = open(conf_path, O_RDONLY);
	if (c_fd < 0)
		return (0);
	map_buffer = NULL;
	r = 1;
	while (get_next_line(c_fd, &line))
	{
		r = (r && parse_line(config, line, &map_buffer));
		free(line);
	}
	if (r && ft_strlen(line) > 0)
		r = !!str_add_back(&map_buffer, ft_strdup(line));
	free(line);
	close(c_fd);
	if (!r || !has_all_elements(config) || !parse_map(config, map_buffer))
		return (str_clear(&map_buffer));
	str_clear(&map_buffer);
	return (1);
}
