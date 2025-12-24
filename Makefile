# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/24 02:09:35 by alebarbo          #+#    #+#              #
#    Updated: 2025/12/24 02:49:10 by alebarbo         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# NAMES
NAME		= philo
NAME_BONUS	= philo_bonus

# PATHS
SOURCE_PATH			= source
SOURCE_PATH_BONUS	=
INCLUDE_PATH		= include
BUILD_PATH			= .build

# SOURCE FILES
SOURCE	= $(addprefix $(SRC_PATH)/, \
			ft_acts.c \
			ft_atoi.c \
			ft_death_gluttony.c \
			ft_forks.c \
			ft_philosophers.c \
			ft_preparing_stage.c \
			ft_print_forks.c \
			)
BONUS_SRC =

# OBJECT FILES
OBJECT			= $(addprefix $(BUILD_PATH)/, $(notdir $(SOURCE:.c=.o)))
OBJECT_BONUS	= $(addprefix $(BUILD_PATH)/, $(notdir $(SOURCE_BONUS:.c=.o)))

# MAKEFLAGS
CCFLAGS	= cc -Wall -Wextra -Werror -ggdb
INCLUDE	= -I$(INCLUDE_PATH)
LDFLAGS	= -pthread

# UTILITY
RM		= rm -f
MKDIR_P	= mkdir -p
RMDIR	= $(RM) -r
MAKE	= make --no-print-directory

.PHONY: all bonus re fclean clean

all: $(NAME)

$(NAME): $(OBJECT)
	@$(RM) $(NAME_BONUS)
	@$(CCFLAGS) $(INCLUDE) $(OBJECT) $(LDFLAGS) -o $@

$(BUILD_PATH)/%.o: $(SOURCE_PATH)/%.c | $(BUILD_PATH)
	@$(CCFLAGS) $(INCLUDE) -c $< -o $@

$(BUILD_PATH):
	@$(MKDIR_P) $(BUILD_PATH)

clean:
	@$(RMDIR) $(BUILD_PATH)

fclean: clean
	@$(RM) $(NAME) $(NAME_BONUS)

re: fclean all

bonus: $(NAME_BONUS)

$(NAME_BONUS): $(OBJECT_BONUS)
	@$(RM) $(NAME)
	@$(CCFLAGS) $(INCLUDE) $(OBJECT_BONUS) $(LDFLAGS) -o $@

$(BUILD_PATH)/%.o: $(SOURCE_PATH_BONUS)/%.c | $(BUILD_PATH)
	@$(CCFLAGS) $(INCLUDE) -c $< -o $@