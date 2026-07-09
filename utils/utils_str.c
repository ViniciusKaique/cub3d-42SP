/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_str.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:45:33 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:45:34 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Conta os caracteres de 'str' até o terminador nulo ('\0').
** Equivalente à strlen() da libc.
*/
int
	ft_strlen(char const *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

/*
** Compara duas strings caractere a caractere.
** Retorna 0 se forem iguais, ou a diferença entre os primeiros
** bytes diferentes (como a strcmp() da libc). Usada só por ft_endwith.
*/
static int
	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i])
	{
		if ((unsigned char)s1[i] != (unsigned char)s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

/*
** Verifica se o caractere 'c' aparece dentro da string 'set'.
** Usado, por exemplo, para validar se um caractere do mapa
** pertence ao conjunto " 01NSEW".
*/
int
	ft_in_set(char c, char const *set)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (c == set[i])
			return (c);
		i++;
	}
	return (0);
}

/*
** Verifica se 'str' termina exatamente com a substring 'end'.
** Usado para checar se o arquivo passado como argumento termina em ".cub".
*/
int
	ft_endwith(char const *str, char const *end)
{
	int	length;
	int	end_length;

	length = ft_strlen(str);
	end_length = ft_strlen(end);
	if (end_length > length)
		return (0);
	return (!ft_strcmp(str + length - end_length, end));
}

/*
** Aloca e devolve uma nova string com 'len' caracteres de 's',
** começando no índice 'start'. Equivalente à substr() da libft.
*/
char
	*ft_substr(char const *s, int start, int len)
{
	int		i;
	int		j;
	char	*str;

	str = (char *)malloc(sizeof(*s) * (len + 1));
	if (!str)
		return (NULL);
	i = 0;
	j = 0;
	while (s[i])
	{
		if (i >= start && j < len)
			str[j++] = s[i];
		i++;
	}
	str[j] = 0;
	return (str);
}
