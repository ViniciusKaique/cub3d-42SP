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

/*
** Libera toda a memória do jogo (config, janela, texturas) e encerra
** o processo com o código passado (exit() não retorna, mas a função
** ainda "return" o código pra manter uma assinatura int). É o único
** ponto de saída do programa, usado no fechamento limpo (ESC / X) e
** também nos erros (via exit_error).
*/
int
	exit_game(t_game *game, int code)
{
	clear_config(&game->config);
	clear_window(&game->window);
	clear_textures(game);
	exit(code);
	return (code);
}

/*
** Função central de erro: imprime a mensagem no formato exigido pelo
** subject ("Error\n" + mensagem, só se 'str' não for NULL) e libera
** tudo (config/janela/texturas) através de exit_game() antes de
** encerrar o programa com EXIT_FAILURE.
*/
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

/*
** Inicializa toda a struct t_game com valores neutros/NULL, ANTES de
** sabermos se o argumento do programa ou o mapa são válidos: config
** com seus valores padrão, nenhuma tecla de movimento pressionada,
** nenhuma textura carregada e nenhuma janela/imagem da miniLibX
** criada ainda. Assim, se precisarmos abortar cedo (ex: sem
** argumento), exit_game() só vai encontrar ponteiros NULL para
** liberar, nunca lixo de memória não inicializada da stack.
*/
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

/*
** Segunda etapa da inicialização, chamada só depois que sabemos que o
** mapa é válido: cria a janela (e ajusta o fov), acha a célula do
** mapa com N/S/E/W e o ângulo inicial da câmera, carrega as imagens
** .xpm das texturas de parede, e pré-calcula as tabelas usadas no
** raycasting (ângulo de cada coluna, seno/cosseno de rotação).
*/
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

/*
** Função executada quando o usuário clica no 'X' para fechar a janela
** do jogo. O subject exige que isso feche a janela e encerre o
** programa de forma limpa, exatamente como o exit_game() já faz.
*/
int
	exit_hook(t_game *game)
{
	return (exit_game(game, EXIT_SUCCESS));
}
