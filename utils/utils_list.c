/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_list.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:45:27 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:45:28 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Aloca e devolve uma cópia completa da string 's1'.
*/
char
	*ft_strdup(char const *s1)
{
	char	*str;
	size_t	i;

	if (!s1)
		return (NULL);
	i = 0;
	while (s1[i])
		i++;
	str = (char *)malloc(sizeof(*str) * (i + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		str[i] = s1[i];
		i++;
	}
	str[i] = 0;
	return (str);
}

/*
** Converte a parte numérica inicial de 'str' para int, ignorando
** espaços em branco à esquerda e aceitando um sinal opcional (+/-).
** Usado para ler os valores R,G,B das cores no arquivo .cub.
*/
int
	ft_atoi(char const *str)
{
	int	i;
	int	is_neg;
	int	res;

	if (!str)
		return (0);
	i = 0;
	while (str[i] == '\t' || str[i] == '\n' || str[i] == '\v'
		|| str[i] == '\f' || str[i] == '\r' || str[i] == ' ')
		i++;
	is_neg = 1;
	if (str[i] == '-')
		is_neg = -1;
	if (is_neg == -1 || str[i] == '+')
		i++;
	res = 0;
	while (str[i] >= '0' && str[i] <= '9')
		res = (res * 10) + (str[i++] - '0');
	return (res * is_neg);
}

/*
** Cria um novo nó com 'content' e o adiciona ao final da lista 'str'.
** Retorna o nó criado, ou NULL se a alocação falhar.
*/
t_str
	*str_add_back(t_str **str, char *content)
{
	t_str	*first;
	t_str	*new;

	if (!content)
		return (NULL);
	new = (t_str *)malloc(sizeof(*new));
	if (!new)
		return (NULL);
	new->content = content;
	new->next = NULL;
	if (!*str)
		*str = new;
	else
	{
		first = *str;
		while ((*str)->next)
			*str = (*str)->next;
		(*str)->next = new;
		*str = first;
	}
	return (new);
}

/*
** Recorta org[start..start+len) como um novo pedaço e adiciona ao
** final de 'str', se 'len' for maior que zero. Usada por ft_split()
** tanto dentro do laço quanto para o último pedaço, após o laço.
*/
static int
	add_piece(t_str **str, char const *org, int start, int len)
{
	if (len <= 0)
		return (1);
	if (!str_add_back(str, ft_substr(org, start, len)))
	{
		str_clear(str);
		return (0);
	}
	return (1);
}

/*
** Separa a string 'org' em uma lista de pedaços (t_str), usando 'sep'
** como separador. Sequências de separadores repetidos não geram pedaços
** vazios (ex: "F   220,100,0" separado por ' ' vira só "F" e "220,100,0").
** Usado tanto para separar identificador+valor quanto "R,G,B" por vírgula.
*/
t_str
	*ft_split(char const *org, char sep)
{
	int		i;
	int		start;
	t_str	*str;

	start = 0;
	i = 0;
	str = NULL;
	while (org[i])
	{
		if (org[i] == sep)
		{
			if (!add_piece(&str, org, start, i - start))
				return (NULL);
			start = i + 1;
		}
		i++;
	}
	if (!add_piece(&str, org, start, i - start))
		return (NULL);
	return (str);
}
