/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:46:19 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 16:00:44 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Junta os 3 valores (R,G,B) da lista 'str' em um único inteiro
** 0xRRGGBB. Retorna -1 se algum valor estiver fora de [0,255].
*/
static int	str_to_color(t_str *str)
{
	int	i;
	int	color;
	int	tmp;

	i = 0;
	color = 0;
	while (str)
	{
		tmp = ft_atoi(str->content);
		if (tmp < 0 || tmp > 255)
			return (-1);
		color = color | (tmp << (16 - (i * 8)));
		i++;
		str = str->next;
	}
	return (color);
}

/*
** Trata uma linha "F R,G,B" ou "C R,G,B" (cor do chão/teto).
** Valida que só existem dígitos, vírgulas e espaços, separa o
** identificador do valor, depois separa R,G,B pela vírgula.
*/
static int	parse_color(t_config *config, int key, char const *line)
{
	int				i;
	int				color;
	unsigned int	*dst;
	t_str			*str[2];

	i = 1;
	while (line[i])
		if (!ft_in_set(line[i++], " ,0123456789"))
			return (0);
	str[0] = ft_split(line, ' ');
	str[1] = NULL;
	if (!str[0] || str_length(str[0]) != 2)
		return (str_clear(&str[0]) || str_clear(&str[1]));
	str[1] = ft_split(str[0]->next->content, ',');
	if (!str[1] || str_length(str[1]) != 3)
		return (str_clear(&str[0]) || str_clear(&str[1]));
	color = str_to_color(str[1]);
	if (color < 0)
		return (str_clear(&str[0]) || str_clear(&str[1]));
	if (key == C_F)
		dst = &config->c[TEX_FLOOR];
	else
		dst = &config->c[TEX_SKY];
	*dst = (unsigned int)color;
	return ((str_clear(&str[0]) || str_clear(&str[1])) | 1);
}

/*
** Identifica o tipo de uma linha do .cub pelos seus 2 primeiros
** caracteres. Qualquer linha que não comece com um identificador
** conhecido é tratada como conteúdo do mapa (C_MAP).
*/
static int	config_key(char const *line)
{
	if (line[0] == 'N' && line[1] == 'O')
		return (C_NO);
	else if (line[0] == 'S' && line[1] == 'O')
		return (C_SO);
	else if (line[0] == 'W' && line[1] == 'E')
		return (C_WE);
	else if (line[0] == 'E' && line[1] == 'A')
		return (C_EA);
	else if (line[0] == 'F' && line[1] == ' ')
		return (C_F);
	else if (line[0] == 'C' && line[1] == ' ')
		return (C_C);
	return (C_MAP);
}

/*
** Delega uma linha NO/SO/WE/EA/F/C para parse_texture ou parse_color,
** e marca o identificador como já visto. Separado de parse_line() só
** para manter as duas funções curtas.
*/
static int
	parse_element(t_config *config, int key, char const *line)
{
	if (key >= C_NO && key <= C_EA)
	{
		if (!parse_texture(config, key, line))
			return (0);
	}
	else if (!parse_color(config, key, line))
		return (0);
	config->set[key] = 1;
	return (1);
}

/*
** Processa uma linha lida do .cub e decide o que fazer com ela:
** - linha vazia: só marca que já vimos uma linha vazia (usada para
**   permitir linhas em branco dentro do próprio mapa);
** - linha repetida de um identificador que já apareceu, ou qualquer
**   elemento fora de ordem depois que o mapa já começou: erro;
** - NO/SO/WE/EA/F/C: delega para parse_element;
** - qualquer outra coisa: é uma linha do mapa, guardada em map_buffer.
*/
int
	parse_line(t_config *config, char const *line, t_str **map_buffer)
{
	static int	empty_in_map = 0;
	static int	content_after = 0;
	int			length;
	int			key;

	length = ft_strlen(line);
	if (length == 0 && config->set[C_MAP])
		empty_in_map = 1;
	if (empty_in_map && content_after)
		return (0);
	if (length == 0)
		return (1);
	key = config_key(line);
	if (key != C_MAP && (config->set[key] || config->set[C_MAP]))
		return (0);
	if (key != C_MAP)
		return (parse_element(config, key, line));
	config->set[key] = 1;
	if (empty_in_map)
		content_after = 1;
	return (!!str_add_back(map_buffer, ft_strdup(line)));
}
