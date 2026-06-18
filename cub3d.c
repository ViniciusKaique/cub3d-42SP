#include "cub3d.h"

/*
** Função executada quando o usuário clica no 'X' para fechar a janela do jogo.
*/
int
	exit_hook(t_game *game)
{
	return (exit_game(game, EXIT_SUCCESS));
}

/*
** Callback executada quando uma tecla é pressionada.
** Define o estado de movimento/rotação correspondente para 1 (ativo).
*/
int
	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_W || keycode == KEY_FORWARD)
		game->move.x = 1;
	else if (keycode == KEY_S || keycode == KEY_BACKWARD)
		game->move.y = 1;
	if (keycode == KEY_A)
		game->x_move.x = 1;
	else if (keycode == KEY_D)
		game->x_move.y = 1;
	if (keycode == KEY_Q || keycode == KEY_LEFT)
		game->rotate.x = 1;
	else if (keycode == KEY_E || keycode == KEY_RIGHT)
		game->rotate.y = 1;
	return (0);
}

/*
** Callback executada quando uma tecla é solta (liberada).
** Define o estado de movimento/rotação correspondente para 0 (inativo),
** e gerencia ações instantâneas como fechar com ESC ou alternar sombras com 'L'.
*/
int
	key_release(int keycode, t_game *game)
{
	if (keycode == KEY_W || keycode == KEY_FORWARD)
		game->move.x = 0;
	else if (keycode == KEY_S || keycode == KEY_BACKWARD)
		game->move.y = 0;
	else if (keycode == KEY_A)
		game->x_move.x = 0;
	else if (keycode == KEY_D)
		game->x_move.y = 0;
	else if (keycode == KEY_Q || keycode == KEY_LEFT)
		game->rotate.x = 0;
	else if (keycode == KEY_E || keycode == KEY_RIGHT)
		game->rotate.y = 0;
	else if (keycode == KEY_ESC)
		return (exit_game(game, EXIT_SUCCESS));
	else if (keycode == KEY_L)
		game->options = game->options ^ FLAG_SHADOWS;
	return (0);
}

/*
** Loop principal do jogo. Executado continuamente pela minilibx.
** Atualiza a posição da câmera se houver movimento ativo, redesenha o cenário
** e empurra a imagem gerada para a janela se houver modificações (update == 1).
*/
int
	main_loop(t_game *game)
{
	static int	update = 1;
	static int	last_opt = 0x00000111;

	// Processa movimento para frente/trás
	if (game->move.x || game->move.y)
		update = move_camera(game, (game->move.x) ? 0 : 1);
	// Processa movimento lateral (strafe A/D)
	if (game->x_move.x || game->x_move.y)
		update = move_perp_camera(game, (game->x_move.x) ? 0 : 1);
	// Processa rotação da câmera
	if (game->rotate.x || game->rotate.y)
		update = rotate_camera(game, (game->rotate.x) ? 0 : 1);
	// Se alguma opção visual (ex: sombras) mudou, força a atualização da tela
	if (last_opt != game->options)
	{
		update = 1;
		last_opt = game->options;
	}
	// Se houve movimento ou mudança nas configurações, redesenha e atualiza a janela
	if (update)
	{
		MAP(game->camera.pos, game->config) = 'A';
		update_screen(game);
		update_window(game);
	}
	update = 0;
	return (0);
}
