/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:44:52 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:44:53 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int
	exit_game(t_game *game, int code)
{
	clear_config(&game->config);
	clear_window(&game->window);
	clear_textures(game);
	exit(code);
	return (code);
}

int
	exit_error(t_game *game, char const *str)
{
	int	written;

	written = 0;
	if (str)
		written = write(STDERR_FILENO, str, ft_strlen(str));
	(void)written;
	exit_game(game, EXIT_FAILURE);
	return (EXIT_FAILURE);
}

void
	init_game(t_game *game)
{
	int	i;

	init_config(&game->config);
	set_pos(&game->move, 0, 0);
	set_pos(&game->x_move, 0, 0);
	set_pos(&game->rotate, 0, 0);
	game->redraw = 1;
	i = 0;
	while (i < TEXTURES)
		game->tex[i++].tex = NULL;
	game->window.ptr = NULL;
	game->window.win = NULL;
	game->window.screen.img = NULL;
}

int
	finish_init(t_game *game)
{
	if (!init_window(&game->window, &game->config))
	{
		return (exit_error(game,
				"Error\nmlx failed to create window or image.\n"));
	}
	find_start_pos(&game->config, &game->camera);
	find_start_angle(&game->config, &game->camera);
	if (!load_textures(game))
		return (exit_error(game, "Error\nfailed to load texture(s).\n"));
	make_tables(game);
	return (1);
}

int
	exit_hook(t_game *game)
{
	return (exit_game(game, EXIT_SUCCESS));
}
