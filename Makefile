# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/07/09 15:45:15 by vinpache          #+#    #+#              #
#    Updated: 2026/07/09 15:45:15 by vinpache         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS			=	main.c game.c \
					utils/utils_str.c utils/utils_list.c utils/utils_pos.c \
					gnl/gnl_utils.c gnl/get_next_line.c gnl/gnl_eof.c \
					config/config.c config/parse.c config/map_check.c config/map.c \
					engine/window.c engine/camera.c engine/draw.c \
					engine/raycast.c engine/dda.c engine/draw_wall.c \
					engine/render.c engine/texture.c engine/timing.c
OBJS			= $(SRCS:.c=.o)

CC				= cc
RM				= rm -f
# -std=gnu17: a mlx.h declara os hooks como "int (*funct)()" (sem
# protótipo). A partir do C23 -- padrão do gcc 15 -- isso passou a
# significar "int (*)(void)", e passar key_press/main_loop (que recebem
# t_game *) virou erro. Fixar gnu17 mantém a semântica antiga e o
# projeto compilando tanto no gcc novo quanto no clang das máquinas 42.
CFLAGS			= -std=gnu17 -O3 -Wall -Wextra -Werror -I.
LIBS			= -Lmlx -lmlx -lXext -lX11 -lm -lbsd
MLX				= mlx/libmlx.a

NAME			= cub3D
HEADER			= cub3d.h

all:			$(NAME)

$(NAME):		$(MLX) $(OBJS)
				$(CC) ${CFLAGS} -o ${NAME} ${OBJS} ${LIBS}

# Sem esta dependência, editar cub3d.h não recompilava nada e o binário
# ficava com a versão antiga das structs/defines.
$(OBJS):		$(HEADER)

bonus:			all

# A própria miniLibX também é código pré-C23 (protótipos sem argumentos,
# ex.: "int mlx_int_deal_shm();" vs. a definição que recebe t_xvar *).
# Sobrescrever o CC dela com -std=gnu17 faz a lib compilar no gcc 15
# sem precisar alterar nenhum arquivo dentro de mlx/.
$(MLX):
				@$(MAKE) -C mlx CC="$(CC) -std=gnu17"

# O "clean" da mlx chama ./configure clean, que exige o Makefile.gen
# gerado pelo ./configure. Num clone novo esse arquivo não existe e o
# make morria com erro, levando "make re"/"make fclean" junto.
clean:
				@if [ -f mlx/Makefile.gen ]; then $(MAKE) -C mlx clean; fi
				$(RM) $(OBJS)

fclean:			clean
				$(RM) $(NAME)

re:				fclean $(NAME)

.PHONY:			all clean fclean re bonus