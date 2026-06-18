#include "engine.h"

/*
** Determina a textura da parede (Norte, Sul, Leste ou Oeste) com base na direção do raio
** e se a colisão ocorreu no eixo X (leste/oeste) ou Y (norte/sul).
*/
int
	wall_direction(t_raysult *ray)
{
	// Se a colisão ocorreu no eixo Y (norte/sul)
	if (ray->side)
		return ((ray->ray_dir.y < 0) ? (TEX_NORTH) : (TEX_SOUTH));
	// Se a colisão ocorreu no eixo X (leste/oeste)
	return ((ray->ray_dir.x < 0) ? (TEX_WEST) : (TEX_EAST));
}

/*
** Inicializa as variáveis necessárias para o algoritmo DDA (Digital Differential Analysis).
** Define a posição inicial na grade, a direção do raio, as distâncias delta e o passo (step).
*/
static void
	init_ray(t_raysult *r, t_camera *c, int column, double camera_x)
{
	r->column = column;
	// Define a posição inicial do raio na grade discreta (posição inteira do mapa)
	set_pos(&r->map_pos, (int)c->pos.x, (int)c->pos.y);
	// Calcula a direção do raio com base no vetor de direção da câmera e no plano de projeção
	set_pos(&r->ray_dir, c->dir.x + c->plane.x * camera_x,
			c->dir.y + c->plane.y * camera_x);
	// Distância que o raio tem que percorrer de uma linha vertical/horizontal para a próxima
	set_pos(&r->delta_dist, fabs(1. / r->ray_dir.x), fabs(1. / r->ray_dir.y));
	// Configura o step (passo na grade) e side_dist (distância para a primeira linha da grade)
	if (r->ray_dir.x < 0.)
	{
		set_pos(&r->step, -1., (r->ray_dir.y < 0.) ? -1. : 1.);
		r->side_dist.x = (r->ray_pos.x - r->map_pos.x) * r->delta_dist.x;
	}
	else
	{
		set_pos(&r->step, 1., (r->ray_dir.y < 0.) ? -1. : 1.);
		r->side_dist.x = (r->map_pos.x + 1. - r->ray_pos.x) * r->delta_dist.x;
	}
	if (r->ray_dir.y < 0.)
		r->side_dist.y = (r->ray_pos.y - r->map_pos.y) * r->delta_dist.y;
	else
		r->side_dist.y = (r->map_pos.y + 1. - r->ray_pos.y) * r->delta_dist.y;
}

/*
** Calcula a distância perpendicular do jogador até a parede atingida.
** Usamos a distância perpendicular (ao invés da euclidiana) para evitar o efeito "olho de peixe" (fisheye),
** onde as paredes parecem curvadas nas bordas da tela.
*/
double
	ray_distance(t_game *game, t_raysult *ray)
{
	double	pos;

	if (ray->side)
	{
		pos = (ray->map_pos.y - game->camera.pos.y + (1. - ray->step.y) / 2.);
		return (fabs(pos / ray->ray_dir.y));
	}
	pos = (ray->map_pos.x - game->camera.pos.x + (1. - ray->step.x) / 2.);
	return (fabs(pos / ray->ray_dir.x));
}

/*
** Executa o algoritmo DDA. Avança o raio bloco a bloco no mapa até atingir uma parede ('1').
*/
void
	ray_cast(t_game *game, t_raysult *ray, int column)
{
	int		hit;
	int		next_side;

	copy_pos(&ray->ray_pos, &game->camera.pos);
	init_ray(ray, &game->camera, column, game->camera_x[column]);
	hit = 0;
	// Loop DDA: avança no mapa até atingir uma parede
	while (!hit)
	{
		// Decide se avança no eixo X ou no eixo Y dependendo de qual interseção está mais próxima
		next_side = (ray->side_dist.x < ray->side_dist.y);
		ray->side_dist.x += ((next_side) ? ray->delta_dist.x : 0.);
		ray->map_pos.x += ((next_side) ? ray->step.x : 0.);
		ray->side_dist.y += ((!next_side) ? ray->delta_dist.y : 0.);
		ray->map_pos.y += ((!next_side) ? ray->step.y : 0.);
		ray->side = !next_side; // 0 = colisão em X, 1 = colisão em Y
		// Verifica se o raio saiu dos limites do mapa
		if (!IN_MAP(ray->map_pos, game->config))
		{
			ray->map_pos.x -= ((!ray->side) ? ray->step.x : 0.);
			ray->map_pos.y -= ((ray->side) ? ray->step.y : 0.);
			hit = 1;
		}
		// Se atingiu uma parede ('1'), interrompe o loop
		else if (MAP(ray->map_pos, game->config) == '1')
			hit = 1;
	}
	// Calcula a distância final e a direção da parede atingida
	ray->distance = ray_distance(game, ray);
	ray->direction = wall_direction(ray);
}
