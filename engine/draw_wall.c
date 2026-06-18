#include "engine.h"

/*
** Inicializa o desenho da parede.
** Calcula a coordenada X exata da parede onde o raio colidiu (wall_x, de 0.0 a 1.0)
** e a mapeia para a coordenada X correspondente na textura (p_tex->x).
*/
static void
	init_draw_wall(t_tex *tex, t_raysult *ray, t_pos *p_tex)
{
	// Se a colisão foi no eixo Y (norte/sul)
	if (ray->side)
		ray->wall_x = ray->ray_pos.x
			+ ((ray->map_pos.y - ray->ray_pos.y
				+ (1. - ray->step.y) / 2.) / ray->ray_dir.y)
			* ray->ray_dir.x;
	// Se a colisão foi no eixo X (leste/oeste)
	else
		ray->wall_x = ray->ray_pos.y
			+ ((ray->map_pos.x - ray->ray_pos.x
				+ (1. - ray->step.x) / 2.) / ray->ray_dir.x)
			* ray->ray_dir.y;
	// Obtém a parte fracionária da colisão (onde no bloco ela bateu, ex: 0.4 de um bloco)
	ray->wall_x -= floor(ray->wall_x);
	// Mapeia a fração para a largura da textura (em pixels)
	p_tex->x = (int)(ray->wall_x * tex->width);
	// Corrige o espelhamento da textura dependendo da direção do olhar
	if (ray->side == 0 && ray->ray_dir.x > 0.)
		p_tex->x = tex->width - p_tex->x - 1.;
	else if (ray->side == 1 && ray->ray_dir.y < 0.)
		p_tex->x = tex->width - p_tex->x - 1.;
}

/*
** Desenha uma linha/fatia vertical da parede na tela correspondente a uma coluna de pixels.
*/
void
	draw_wall(t_game *g, t_raysult *r)
{
	int		i[2];
	t_pos	p_tex;
	t_tex	*tex;
	t_pos	pixel;

	// Seleciona a textura correta com base na direção da parede (NO, SO, WE, EA)
	tex = &g->tex[r->direction];
	// Define o pixel inicial (no topo da fatia da parede)
	set_pos(&pixel, r->column, MAX(0, g->window.half.y - (r->height / 2.)));
	// Se a textura não estiver carregada, renderiza uma cor sólida com sombreamento
	if (!tex->tex)
	{
		draw_vertical_line(&g->window, &pixel, r->height,
			distance_shade(g->options,
			g->config.c[r->direction], r->distance));
		return ;
	}
	// Inicializa os cálculos de textura para esta parede
	init_draw_wall(tex, r, &p_tex);
	i[1] = MAX(0, g->window.half.y - (r->height / 2.));
	i[0] = 0;
	// Loop vertical para desenhar cada pixel da fatia da parede
	while (i[0] < r->height && (pixel.y = i[1]++) < g->window.size.y)
	{
		// Calcula a coordenada Y correspondente na textura
		p_tex.y = (int)((pixel.y * 2 - g->window.size.y + r->height)
				* ((tex->height / 2.) / r->height));
		// Desenha o pixel na tela com a cor da textura e aplicando o sombreamento de distância
		draw_pixel(&g->window, &pixel, distance_shade(g->options,
			get_tex_color(tex, &p_tex), r->distance));
		i[0]++;
	}
}
