#include "config.h"

/*
** Conta as colunas formadas por paredes ('1') em uma linha de borda.
** Retorna 0 se houver qualquer caractere que não seja parede ou espaço vazio.
*/
int
	count_check_columns(char const *line)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (line[i])
	{
		if (line[i] == '1')
			j++;
		else if (line[i] != ' ')
			return (0); // Borda inválida (contém '0', spawn, etc)
		i++;
	}
	return (j);
}

/*
** Valida as bordas superior (primeira linha) e inferior (última linha) do mapa.
** Ambas devem conter apenas paredes ('1') e espaços vazios.
*/
int
	check_top_bottom_borders(t_str *map_buffer)
{
	int		first_line;
	int		last_line;
	t_str	*last;

	if (!map_buffer)
		return (0);
	// Conta paredes na primeira linha
	first_line = count_check_columns(map_buffer->content);
	// Busca a última linha
	last = str_last(map_buffer);
	if (last)
		last_line = count_check_columns(last->content);
	else
		last_line = 0;
	// Ambas as bordas superior/inferior devem ser válidas e coerentes
	if (first_line == last_line)
		return (first_line);
	return (0);
}

/*
** Valida as bordas esquerda e direita do mapa.
** A primeira e a última coluna de cada linha devem ser paredes ('1').
*/
int
	check_left_right_borders(t_str *map_buffer)
{
	int				i;
	int				first;
	int				last;

	if (!map_buffer)
		return (0);
	i = 0;
	// Percorre cada linha do mapa
	while (map_buffer)
	{
		first = 0;
		// Pula os espaços em branco iniciais à esquerda
		while (map_buffer->content[first] == ' ')
			first++;
		last = ft_strlen(map_buffer->content) - 1;
		// Pula os espaços em branco finais à direita
		while (last > 0 && last == ' ')
			last--;
		// Valida se o primeiro e o último caracteres visíveis são paredes ('1')
		if (last <= 1
			|| map_buffer->content[first] != '1'
			|| map_buffer->content[last] != '1')
			return (0);
		map_buffer = map_buffer->next;
		i++;
	}
	return (i); // Retorna a quantidade de linhas validadas
}

/*
** Valida se o mapa contém apenas caracteres permitidos (" 01NSEW")
** e se a quantidade de colunas (largura) é consistente em todas as linhas.
*/
int
	check_valid(t_config *config, t_str *map_buffer)
{
	int	i;
	int	col;

	while (map_buffer)
	{
		i = 0;
		col = 0;
		while (map_buffer->content[i])
		{
			// Verifica se o caractere atual é válido para o subject v12.0
			if (!ft_in_set(map_buffer->content[i], VALID_MAP_CHARACTERS))
				return (0);
			if (map_buffer->content[i++] != ' ')
				col++;
		}
		// Verifica se a largura desta linha é igual à largura esperada do mapa
		if (col != config->columns)
			return (0);
		map_buffer = (map_buffer)->next;
	}
	return (1);
}
