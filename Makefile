# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: alebarbo <alebarbo@student.42porto.com>    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/24 02:09:35 by alebarbo          #+#    #+#              #
#    Updated: 2025/12/24 06:19:13 by alebarbo         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# NAMES
NAME		= philo
NAME_BONUS	= philo_bonus

# PATHS
SOURCE_PATH			= source
SOURCE_PATH_BONUS	= source_bonus
INCLUDE_PATH		= include
INCLUDE_PATH_BONUS	= include_bonus
BUILD_PATH			= .build
BUILD_PATH_BONUS	= .build_bonus

# SOURCE FILES
SOURCE	= $(addprefix $(SOURCE_PATH)/, \
			ft_acts.c \
			ft_atoi.c \
			ft_death_gluttony.c \
			ft_forks.c \
			ft_philosophers.c \
			ft_preparing_stage.c \
			ft_print_forks.c \
)
BONUS_SOURCE = $(addprefix $(SOURCE_PATH_BONUS)/, \
)

# OBJECT FILES
OBJECT			= $(addprefix $(BUILD_PATH)/, $(notdir $(SOURCE:.c=.o)))
OBJECT_BONUS	= $(addprefix $(BUILD_PATH_BONUS)/, $(notdir $(SOURCE_BONUS:.c=.o)))

# MAKEFLAGS
CCFLAGS	= cc -Wall -Wextra -Werror -ggdb -fsanitize=thread
INCLUDE	= -I$(INCLUDE_PATH)
INCLUDE_BONUS = -I$(INCLUDE_PATH_BONUS)
LDFLAGS	= -pthread

# UTILITY
RM		= rm -f
MKDIR_P	= mkdir -p
RMDIR	= $(RM) -r
MAKE	= make --no-print-directory

.PHONY: all bonus re fclean clean

all: $(NAME)

$(NAME): $(OBJECT)
	@$(CCFLAGS) $(INCLUDE) $(OBJECT) $(LDFLAGS) -o $@

$(BUILD_PATH)/%.o: $(SOURCE_PATH)/%.c | $(BUILD_PATH)
	@$(CCFLAGS) $(INCLUDE) -c $< -o $@

$(BUILD_PATH):
	@$(MKDIR_P) $(BUILD_PATH)

clean:
	@$(RMDIR) $(BUILD_PATH)
	@$(RMDIR) $(BUILD_PATH_BONUS)

fclean: clean
	@$(RM) $(NAME) $(NAME_BONUS)

re: fclean all

bonus: $(NAME_BONUS)

$(NAME_BONUS): $(OBJECT_BONUS)
	@$(CCFLAGS) $(INCLUDE_BONUS) $(OBJECT_BONUS) $(LDFLAGS) -o $@

$(BUILD_PATH_BONUS)/%.o: $(SOURCE_PATH_BONUS)/%.c | $(BUILD_PATH_BONUS)
	@$(CCFLAGS) $(INCLUDE_BONUS) -c $< -o $@

$(BUILD_PATH_BONUS):
	@$(MKDIR_P) $(BUILD_PATH_BONUS)