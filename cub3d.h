/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/09 15:44:58 by vinpache          #+#    #+#             */
/*   Updated: 2026/07/09 15:44:58 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <math.h>
# include <sys/time.h>
# include "mlx/mlx.h"

// ---------------------------------------------------------------------
// Teclas exigidas pelo subject: W/A/S/D movem o jogador pelo labirinto,
// e as setas esquerda/direita giram a câmera para os lados. A miniLibX
// Linux entrega o "keysym" X11 (de <X11/keysymdef.h>) no keycode do
// key_press/key_release; os valores abaixo são XK_w, XK_a, XK_s, XK_d,
// XK_Left, XK_Right e XK_Escape.
// ---------------------------------------------------------------------
# define KEY_W		0x0077
# define KEY_A		0x0061
# define KEY_S		0x0073
# define KEY_D		0x0064
# define KEY_LEFT	0xff51
# define KEY_RIGHT	0xff53
# define KEY_ESC	0xff1b

// Números de evento X11 que a miniLibX repassa para mlx_hook()
# define X_EVENT_KEY_PRESS		2
# define X_EVENT_KEY_RELEASE	3
# define X_EVENT_EXPOSE			12
# define X_EVENT_EXIT			17

// Máscaras de evento X11 (de <X11/X.h>). São OBRIGATÓRIAS no 3º
// argumento de mlx_hook(): ao entrar em mlx_loop(), a miniLibX chama
// mlx_int_set_win_event_mask(), que SOBRESCREVE a máscara da janela com
// o OR das máscaras registradas nos hooks. Passar 0 aqui apaga a máscara
// que mlx_new_window() havia definido e o servidor X para de entregar os
// eventos de teclado -- ou seja, os controles morrem silenciosamente.
// (valores de KeyPressMask, KeyReleaseMask, ExposureMask e
// StructureNotifyMask, que são 1<<0, 1<<1, 1<<15 e 1<<17)
# define MASK_KEY_PRESS			0x00001
# define MASK_KEY_RELEASE		0x00002
# define MASK_EXPOSURE			0x08000
# define MASK_STRUCTURE			0x20000

// Tamanho do pedaço lido do disco a cada read() do get_next_line
# define BUFFER_SIZE 128

// Caracteres válidos para a posição inicial do jogador (spawn) e para
// o conteúdo do mapa em geral (o subject exige exatamente esses 6)
# define DIRECTIONS "NSEW"
# define VALID_MAP_CHARACTERS " 01NSEW"

// Células por onde o jogador pode andar. Tudo que não está aqui ('1' e
// o espaço de preenchimento das linhas curtas) bloqueia o movimento e
// interrompe o raio no DDA.
# define WALKABLE "0NSEW"

// Identificadores de cada elemento do arquivo .cub. C_MAP é o valor
// "coringa" devolvido para qualquer linha que não seja NO/SO/WE/EA/F/C
// (ou seja, uma linha do próprio mapa). C_LAST é o tamanho do array
// config->set (precisa de um slot a mais para o próprio C_MAP).
# define C_NO		0
# define C_SO		1
# define C_WE		2
# define C_EA		3
# define C_F		4
# define C_C		5
# define C_MAP		6
# define C_LAST		7

// 4 texturas de parede (Norte/Sul/Oeste/Leste, exigidas pelo subject).
// O chão e o teto só têm cor sólida (TEX_FLOOR/TEX_SKY), por isso não
// entram na contagem TEXTURES nem têm um t_tex próprio.
# define TEXTURES	4
# define TEX_NORTH	0
# define TEX_SOUTH	1
# define TEX_WEST	2
# define TEX_EAST	3
# define TEX_SKY	4
# define TEX_FLOOR	5
# define N_COLORS	6

// Proporção largura/altura "ideal" (16:9), usada para ajustar o FOV
// quando a janela tem uma proporção diferente
# define BEST_RATIO	1.7777777778

// Teto para o delta time (em segundos) de um frame. Sem esse limite, uma
// pausa longa (janela minimizada, processo suspenso) geraria um delta
// enorme e o jogador daria um salto grande o suficiente para ATRAVESSAR
// uma parede, já que a colisão só olha a célula de destino. Com 0.1s e
// MOVE_SPEED de 3 células/s, o passo máximo é 0.3 célula.
# define MAX_DELTA	0.1

// ---------------------------------------------------------------------
// Estruturas de dados usadas no projeto inteiro
// ---------------------------------------------------------------------

// Um ponto/vetor 2D genérico. Usado tanto para posições/direções da câmera
// quanto para coordenadas de pixel na tela ou na textura.
typedef struct s_pos
{
	double	x;
	double	y;
}				t_pos;

// Lista encadeada simples de strings, usada para juntar as linhas do
// arquivo .cub (get_next_line devolve uma linha por vez) e para separar
// uma linha em pedaços (ft_split), por exemplo "220,100,0" -> "220" "100" "0"
typedef struct s_str
{
	char			*content;
	struct s_str	*next;
}				t_str;

// Configuração lida do arquivo .cub: tamanho de janela pedido, caminhos
// das texturas, cores, e o mapa em si (já convertido para um array de int).
typedef struct s_config
{
	int			requested_height;
	int			requested_width;
	int			*map;
	int			rows;
	int			columns;
	double		rotate_speed;
	double		move_speed;
	char		*tex_path[TEXTURES];
	unsigned	c[N_COLORS];
	int			set[C_LAST];
	double		fov;
}				t_config;

// Uma textura de parede carregada de um arquivo .xpm
typedef struct s_tex
{
	char	*path;
	void	*tex;
	void	*ptr;
	int		width;
	int		height;
	int		bpp;
	int		size_line;
	int		endian;
}				t_tex;

// Imagem da miniLibX usada como "tela" (buffer de pixels da janela)
typedef struct s_image
{
	void	*img;
	void	*ptr;
	int		bpp;
	int		size_line;
	int		endian;
}				t_image;

typedef struct s_window
{
	void		*ptr;
	void		*win;
	t_image		screen;
	t_pos		size;
	t_pos		half;
	double		ratio;
}				t_window;

typedef struct s_camera
{
	t_pos	pos;
	t_pos	dir;
	t_pos	x_dir;
	t_pos	plane;
}				t_camera;

// Resultado de um raio lançado pelo algoritmo DDA: onde ele bateu,
// a que distância, em que direção da parede, etc.
typedef struct s_raysult
{
	int			column;
	double		distance;
	int			direction;
	int			side;
	int			height;
	t_pos		ray_pos;
	t_pos		ray_dir;
	t_pos		map_pos;
	t_pos		side_dist;
	t_pos		delta_dist;
	t_pos		step;
	double		wall_x;
}				t_raysult;

typedef struct s_game
{
	t_config	config;
	t_window	window;
	t_camera	camera;
	t_tex		tex[TEXTURES];
	t_pos		move;
	t_pos		x_move;
	t_pos		rotate;
	int			redraw;
	double		delta;
	double		camera_x[1920];
}				t_game;

// get_next_line precisa lembrar, entre uma chamada e outra, o que já foi
// lido de CADA arquivo aberto (pode haver várias chamadas com fds
// diferentes intercaladas). t_fd guarda, por descritor de arquivo, a
// lista de pedaços ainda não devolvidos como linha.
typedef struct s_fd
{
	int				fd;
	t_str			*str;
	struct s_fd		*next;
}				t_fd;

// ---------------------------------------------------------------------
// Protótipos: só das funções chamadas de FORA do arquivo onde nascem
// (as auxiliares internas de cada arquivo são "static" e não aparecem aqui)
// ---------------------------------------------------------------------

// utils/utils_str.c
int		ft_strlen(char const *str);
int		ft_in_set(char c, char const *set);
int		ft_endwith(char const *str, char const *end);
char	*ft_substr(char const *s, int start, int len);

// utils/utils_list.c
char	*ft_strdup(char const *s1);
int		ft_atoi(char const *str);
t_str	*ft_split(char const *org, char sep);
t_str	*str_add_back(t_str **str, char *content);

// utils/utils_pos.c
int		str_length(t_str *str);
t_str	*str_last(t_str *str);
int		str_clear(t_str **list);
void	set_pos(t_pos *pos, double x, double y);
void	copy_pos(t_pos *pos, t_pos *org);

// gnl/gnl_utils.c
t_fd	*find_fd(t_fd **list, int fd, int *new);
int		find_nl(t_str *str, char *sim_str);
int		read_file(t_str **str, char *buffer, int fd);
int		read_file_until_nl(t_str **str, int fd);
int		malloc_next_line(t_str **str, char **line);

// gnl/get_next_line.c
int		free_all(t_fd **list, int fd, char *buf);
int		get_next_line(int fd, char **line);

// gnl/gnl_eof.c
int		read_ahead(t_str **str, int fd, t_fd **list);

// config/config.c
void	init_config(t_config *config);
int		clear_config(t_config *config);
int		parse_texture(t_config *config, int key, char const *line);

// config/parse.c
int		parse_line(t_config *config, char const *line, t_str **map_buffer);

// config/map_check.c
int		map_width(t_str *map_buffer);
int		check_valid(t_str *map_buffer);
int		copy_map(t_config *config, t_str *map_buffer, int *map);
int		check_closed(t_config *config, int *map);

// config/map.c
int		map_at(t_pos pos, t_config *config);
int		in_map(t_pos pos, t_config *config);
int		parse_config(t_config *config, char const *conf_path);

// engine/window.c
int		init_window(t_window *window, t_config *config);
int		clear_window(t_window *window);
void	update_window(t_game *game);

// engine/camera.c
void	find_start_pos(t_config *config, t_camera *camera);
void	find_start_angle(t_config *config, t_camera *camera);
int		move_camera(t_game *game, int direction);
int		move_perp_camera(t_game *game, int direction);
int		rotate_camera(t_game *game, int dir);

// engine/draw.c
int		get_tex_color(t_tex *tex, t_pos *pos);
void	draw_pixel(t_window *w, t_pos *pos, int color);
int		draw_vertical_line(t_window *window, t_pos *start,
			int length, int color);
int		draw_rectangle(t_window *window, t_pos *p1, t_pos *p2, int color);

// engine/raycast.c
int		wall_direction(t_raysult *ray);
void	init_ray(t_raysult *r, t_camera *c, int column, double camera_x);
double	ray_distance(t_game *game, t_raysult *ray);
void	init_draw_wall(t_tex *tex, t_raysult *ray, t_pos *p_tex);

// engine/dda.c
void	ray_cast(t_game *game, t_raysult *ray, int column);

// engine/draw_wall.c
void	draw_wall(t_game *g, t_raysult *r);

// engine/render.c
void	update_screen(t_game *game);
int		load_textures(t_game *game);

// engine/timing.c
double	frame_delta(void);

// engine/texture.c
double	ft_max(double a, double b);
void	clear_textures(t_game *game);
void	make_tables(t_game *game);

// game.c
int		exit_game(t_game *game, int code);
int		exit_error(t_game *game, char const *str);
void	init_game(t_game *game);
int		finish_init(t_game *game);
int		exit_hook(t_game *game);

#endif
