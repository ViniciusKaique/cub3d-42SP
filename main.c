/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:44:37 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:44:38 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Callback executada quando uma tecla é pressionada. game->move,
** game->x_move e game->rotate são pares de "flags" (campo .x e .y)
** usados como dois booleanos: move.x = 1 significa "andando para
** frente", move.y = 1 significa "andando para trás". main_loop() lê
** essas flags a cada frame para saber se e para que lado mover a
** câmera. W/S controlam move, A/D controlam x_move (strafe), e as
** setas esquerda/direita controlam rotate.
*/
static int
	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_W)
		game->move.x = 1;
	else if (keycode == KEY_S)
		game->move.y = 1;
	if (keycode == KEY_A)
		game->x_move.x = 1;
	else if (keycode == KEY_D)
		game->x_move.y = 1;
	if (keycode == KEY_LEFT)
		game->rotate.x = 1;
	else if (keycode == KEY_RIGHT)
		game->rotate.y = 1;
	return (0);
}

/*
** Callback executada quando uma tecla é solta (liberada). Zera a
** mesma flag que key_press() ligou, parando o movimento/rotação
** correspondente. ESC é tratado aqui e fecha o jogo imediatamente
** (exigido pelo subject).
*/
static int
	key_release(int keycode, t_game *game)
{
	if (keycode == KEY_W)
		game->move.x = 0;
	else if (keycode == KEY_S)
		game->move.y = 0;
	else if (keycode == KEY_A)
		game->x_move.x = 0;
	else if (keycode == KEY_D)
		game->x_move.y = 0;
	else if (keycode == KEY_LEFT)
		game->rotate.x = 0;
	else if (keycode == KEY_RIGHT)
		game->rotate.y = 0;
	else if (keycode == KEY_ESC)
		return (exit_game(game, EXIT_SUCCESS));
	return (0);
}

/*
** Loop principal do jogo, chamado pela miniLibX a cada frame. 'update'
** começa em 1 (static) para garantir que o primeiro frame seja
** desenhado mesmo antes de qualquer tecla ser pressionada. Move e/ou
** gira a câmera conforme as flags ligadas por key_press(), usando o
** próprio valor de move.y/x_move.y/rotate.y como direção (0 ou 1,
** já que só um lado de cada par fica ativo por vez), e só redesenha
** a tela quando algo de fato mudou.
*/
static int
	main_loop(t_game *game)
{
	static int	update = 1;

	if (game->move.x || game->move.y)
		update = move_camera(game, (int)game->move.y);
	if (game->x_move.x || game->x_move.y)
		update = move_perp_camera(game, (int)game->x_move.y);
	if (game->rotate.x || game->rotate.y)
		update = rotate_camera(game, (int)game->rotate.y);
	if (update)
	{
		update_screen(game);
		update_window(game);
	}
	return (0);
}

/*
** Ponto de entrada: zera 'game' antes de qualquer possível erro (para
** que exit_error()/exit_game() só encontrem ponteiros NULL, nunca
** lixo de memória da stack), valida o argumento (exatamente um mapa
** .cub), faz o parsing do arquivo, cria a janela, carrega as
** texturas, registra os callbacks de teclado e de fechamento da
** janela, e entrega o controle ao loop de eventos da miniLibX.
*/
int
	main(int argc, char **argv)
{
	t_game	game;

	init_game(&game);
	if (argc != 2)
		return (exit_error(&game, "Error\nno map specified.\n"));
	if (!parse_config(&game.config, argv[1]))
		return (exit_error(&game, "Error\ninvalid map.\n"));
	if (!finish_init(&game))
		return (EXIT_FAILURE);
	mlx_hook(game.window.win, X_EVENT_KEY_PRESS, 0, &key_press, &game);
	mlx_hook(game.window.win, X_EVENT_KEY_RELEASE, 0, &key_release, &game);
	mlx_hook(game.window.win, X_EVENT_EXIT, 0, &exit_hook, &game);
	mlx_loop_hook(game.window.ptr, &main_loop, &game);
	mlx_loop(game.window.ptr);
	return (EXIT_SUCCESS);
}
