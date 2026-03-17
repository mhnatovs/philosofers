# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mhnatovs <mhnatovs@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/07 15:56:38 by mhnatovs          #+#    #+#              #
#    Updated: 2025/12/27 16:17:15 by mhnatovs         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= philo

SRC		= main.c \
		init.c \
		utils.c \
		validation.c \
		routine.c \
		routine_utils_1.c \
		routine_utils_2.c

OBJ_DIR	= obj
OBJ		= $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))

CC		= cc

FLAGS	= -Wextra -Werror -Wall

all:	$(NAME)

$(NAME):	$(OBJ)
		$(CC) $(FLAGS) $(OBJ) -o $(NAME) -lpthread

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
		$(CC) $(FLAGS) -c $< -o $@

$(OBJ_DIR):
		mkdir -p $(OBJ_DIR)

clean:
		rm -f $(OBJ)

fclean:	clean
		rm -f $(NAME)
		
re:		fclean all

.PHONY:	all clean fclean re