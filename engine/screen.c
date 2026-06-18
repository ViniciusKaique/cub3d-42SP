#include "engine.h"

/*
** Atualiza e renderiza um frame inteiro do jogo desenhando coluna por coluna de pixels.
*/
void
	update_screen(t_game *game)
{
	t_window	*w;
	int			i;
	t_raysult	ray;
	t_pos		start;

	w = &game->window;
	set_pos(&start, 0, 0);
	// Limpa a tela desenhando um retângulo preto de fundo
	draw_rectangle(w, &start, &w->size, 0x0);
	i = 0;
	// Loop que percorre todas as colunas horizontais da janela (ex: 848 colunas)
	while (i < w->size.x)
	{
		// Lança um raio para a coluna atual 'i' usando DDA
		ray_cast(game, &ray, i);
		// Calcula a altura proporcional da parede que deve ser desenhada na tela
		ray.height = fabs(w->size.y / ray.distance);
		// Desenha a fatia vertical da parede
		draw_wall(game, &ray);
		// Se a parede não ocupar a tela inteira, desenha o céu (teto) e o chão nas partes vazias
		if (ray.height < game->window.size.y)
			draw_sky_floor(game, &ray);
		i++;
	}
}
