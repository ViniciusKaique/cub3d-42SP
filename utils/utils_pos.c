/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_pos.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:45:30 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:45:31 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

/*
** Conta quantos elementos (nós) existem na lista encadeada 'str'.
*/
int
	str_length(t_str *str)
{
	int	i;

	i = 0;
	while (str)
	{
		str = str->next;
		i++;
	}
	return (i);
}

/*
** Devolve o último nó da lista 'str' (ou NULL se a lista estiver vazia).
*/
t_str
	*str_last(t_str *str)
{
	if (!str)
		return (NULL);
	while (str->next)
		str = str->next;
	return (str);
}

/*
** Libera todos os nós da lista 'list' (e o conteúdo de cada um),
** e zera o ponteiro da lista. Sempre retorna 0, para poder ser
** encadeado em expressões de retorno tipo "return (str_clear(&x));".
*/
int
	str_clear(t_str **list)
{
	t_str	*tmp;

	while (*list)
	{
		tmp = (*list)->next;
		free((*list)->content);
		free(*list);
		(*list) = tmp;
	}
	return (0);
}

/*
** Atribui x e y a um t_pos.
*/
void
	set_pos(t_pos *pos, double x, double y)
{
	pos->x = x;
	pos->y = y;
}

/*
** Copia as coordenadas de 'org' para 'pos'.
*/
void
	copy_pos(t_pos *pos, t_pos *org)
{
	pos->x = org->x;
	pos->y = org->y;
}
