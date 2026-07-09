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
					engine/render.c engine/texture.c
OBJS			= $(SRCS:.c=.o)

CC				= cc
RM				= rm -f
CFLAGS			= -O3 -Wall -Wextra -Werror -I.
LIBS			= -Lmlx -lmlx -lXext -lX11 -lm -lbsd
MLX				= mlx/libmlx.a

NAME			= cub3D

all:			$(NAME)

$(NAME):		$(MLX) $(OBJS)
				cc ${CFLAGS} -o ${NAME} ${OBJS} ${LIBS}

bonus:			all

$(MLX):
				@$(MAKE) -C mlx

clean:
				@$(MAKE) -C mlx clean
				$(RM) $(OBJS)

fclean:			clean
				$(RM) $(NAME)

re:				fclean $(NAME)

.PHONY:			all clean fclean re bonus