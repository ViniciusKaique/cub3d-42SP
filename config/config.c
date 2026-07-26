/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:46:09 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:59:34 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Preenche 'config' com os valores padrão antes de ler o arquivo .cub:
** tamanho de janela padrão, nenhuma textura carregada, cores de parede
** "de reserva" (usadas se uma textura não carregar), e nenhum elemento
** do .cub marcado como já lido (config->set).
**
** move_speed está em CÉLULAS POR SEGUNDO e rotate_speed em RADIANOS POR
** SEGUNDO (2 rad/s ≈ 115°/s): as duas são multiplicadas pelo delta time
** do frame, então não dependem da velocidade da máquina.
*/
void	init_config(t_config *config)
{
	int	i;

	config->requested_width = 848;
	config->requested_height = 480;
	i = 0;
	while (i < TEXTURES)
		config->tex_path[i++] = NULL;
	config->c[TEX_NORTH] = 0xFFFFFF;
	config->c[TEX_SOUTH] = 0xCCCCCC;
	config->c[TEX_WEST] = 0xFF44FF;
	config->c[TEX_EAST] = 0x44FF44;
	config->c[TEX_SKY] = 0x33C6E3;
	config->c[TEX_FLOOR] = 0xA0764C;
	config->map = NULL;
	config->rows = 0;
	config->columns = 0;
	config->rotate_speed = 2.;
	config->move_speed = 3.;
	config->fov = .66;
	i = 0;
	while (i < C_LAST)
		config->set[i++] = 0;
}

/*
** Libera a memória alocada dentro de 'config' (caminhos de textura e mapa).
*/
int	clear_config(t_config *config)
{
	int	i;

	i = 0;
	while (i < TEXTURES)
	{
		if (config->tex_path[i])
			free(config->tex_path[i]);
		config->tex_path[i] = NULL;
		i++;
	}
	if (config->map)
		free(config->map);
	config->map = NULL;
	return (0);
}

/*
** Recorta os espaços em branco no início/fim de 'line' a partir do
** índice 'start' e devolve uma cópia alocada só do caminho do arquivo.
** Usado para ler o caminho depois do identificador (NO/SO/WE/EA).
*/
static char	*path_from_line(int start, char const *line)
{
	int		start_def;
	int		end;
	char	*path;

	start_def = start;
	while (line[start] && line[start] == ' ')
		start++;
	end = ft_strlen(line);
	while (line[end] == ' ')
		end--;
	if (start == start_def || end - start <= 0)
		return (NULL);
	path = ft_substr(line, start, end - start);
	if (!path)
		return (NULL);
	return (path);
}

/*
** Converte o identificador (C_NO/C_SO/C_WE/C_EA) no índice usado nos
** arrays de textura (TEX_NORTH..TEX_EAST).
*/
static int	texture_index(int key)
{
	if (key == C_NO)
		return (TEX_NORTH);
	else if (key == C_SO)
		return (TEX_SOUTH);
	else if (key == C_WE)
		return (TEX_WEST);
	return (TEX_EAST);
}

/*
** Trata uma linha "NO/SO/WE/EA ./caminho_da_textura", guardando o
** caminho em config->tex_path no slot correto.
*/
int	parse_texture(t_config *config, int key, char const *line)
{
	char	*path;
	int		index;

	index = texture_index(key);
	if (config->tex_path[index])
	{
		free(config->tex_path[index]);
		config->tex_path[index] = NULL;
	}
	path = path_from_line(2, line);
	if (!path)
		return (0);
	config->tex_path[index] = path;
	return (1);
}
