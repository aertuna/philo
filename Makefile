# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aertuna <aertuna@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/08/24 17:07:09 by aertuna           #+#    #+#              #
#    Updated: 2024/08/31 15:45:40 by aertuna          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo

SRCS= init.c philo.c philo_move.c utils.c utils2.c
OBJS = $(SRCS:.c=.o)
CC = gcc
CFLAGS = -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) -o $(NAME) $(OBJS) $(CFLAGS)
clean:
	rm -f $(OBJS)

fclean:clean
	rm -f $(NAME)

re: clean all

.PHONY : all clean fclean re
