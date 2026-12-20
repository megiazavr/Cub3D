# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ncruz-ne <ncruz-ne@student.42lisboa.com>   +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/02 19:37:50 by ncruz-ne          #+#    #+#              #
#    Updated: 2026/12/20 18:08:34 by ncruz-ne         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= cub3D
NAME_DB		= cub3D_db

SRC_DIR 	= src
OBJ_DIR 	= obj
OBJ_DIR_DB 	= obj_db

PARS_SRC	= $(addprefix $(SRC_DIR)/parsing/, color.c matrix.c parsing.c \
				parsing_texture.c parsing_helper.c)
EXEC_SRC	= $(addprefix $(SRC_DIR)/execution/, buttons.c delta_time.c \
				fisheye.c frame.c lut.c \
				player_pos.c render.c )
SRC			= $(addprefix $(SRC_DIR)/, main.c frees.c exit.c win_init.c) \
				$(PARS_SRC) $(EXEC_SRC)
OBJ 		= $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))
OBJ_DB 		= $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR_DB)/%.o,$(SRC))

HEADERS 	= $(addprefix include/, cub3D.h cub3D_err.h)

LIBS_DIR	= ./libs
LIBFT		= $(LIBS_DIR)/libft/libft.a
MLX_DIR		= $(LIBS_DIR)/minilibx-linux

UNAME_S		:= $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
MLX_LIB_NAME	= mlx
X11_INC			= -I/opt/X11/include
X11_LIB			= -L/opt/X11/lib
else
MLX_LIB_NAME	= mlx_Linux
X11_INC			=
X11_LIB			= -L/usr/lib
endif

MLX			= $(MLX_DIR)/lib$(MLX_LIB_NAME).a

CC			= cc
CPPFLAGS	= -Iinclude -I$(MLX_DIR) $(X11_INC)
CFLAGS		= -Wall -Wextra -Werror
LDFLAGS		= -L$(LIBS_DIR)/libft -L$(MLX_DIR) $(X11_LIB)
LDLIBS		= -lft -l$(MLX_LIB_NAME) -lXext -lX11 -lm -lz
DB_FLAGS	= -g

RM 			= rm -f

ARG			= "  maps/f.cub   "

TEST_DIR		= test_logs
SIM_LOG			= sim_log
STDERR_LOG		= sim_stderr
VALG_LOG		= valg_out
HELG_LOG		= helg_out

ESC             := $(shell printf '\033')
COLOR_RESET     := $(ESC)[0m
VIOLET			:= $(ESC)[38;2;180;140;230m
# DARK_VIOLET     := $(ESC)[38;2;148;0;211m
GREEN           := $(ESC)[32m
# RED             := $(ESC)[31m
# BRIGHT_GREEN    := $(ESC)[92m
# LIGHT_GREEN     := $(ESC)[38;2;144;238;144m
# SPRING_GREEN    := $(ESC)[38;2;0;255;127m
# SOFT_LIME       := $(ESC)[38;2;180;255;180m

SUCCESS         := $(ESC)[38;2;144;238;144m
SUCCESS_BOLD    := $(ESC)[38;2;0;255;127m
INFO            := $(ESC)[38;2;173;216;230m
PATH_COLOR      := $(ESC)[38;2;221;160;221m
# WARNING         := $(ESC)[38;2;255;215;0m
# ERROR_COLOR     := $(ESC)[38;2;255;127;127m
# MUTED           := $(ESC)[38;2;190;190;190m


all: $(NAME)

$(NAME): $(OBJ) $(LIBFT) $(MLX)
	$(CC) $(OBJ) $(LDFLAGS) $(LDLIBS) -o $@
	@printf "%b compiled.\n" "$(GREEN)$@$(COLOR_RESET)"

$(LIBFT):
	$(MAKE) -C $(LIBS_DIR)/libft

$(MLX):
	@if [ ! -d $(MLX_DIR) ]; then \
		cd $(LIBS_DIR) && git clone https://github.com/42paris/minilibx-linux.git; \
	fi
	@cd $(MLX_DIR) && ./configure
	@$(MAKE) -C "$(MLX_DIR)"
	@echo "\n$(MLX) compiled.\n"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	@$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
	@printf "%b created.\n" "$(SUCCESS)$@$(COLOR_RESET)"

clean:
	@$(RM) $(OBJ)
	@$(RM) -r $(OBJ_DIR)
	@$(MAKE) -C $(LIBS_DIR)/libft clean
	@$(MAKE) -C $(MLX_DIR) clean
	@printf "$(INFO)All object files removed.$(COLOR_RESET)\n"

fclean: clean
	@$(RM) $(NAME)
	@make -C $(LIBS_DIR)/libft fclean
	@$(RM) $(MLX)
	@printf "$(INFO)Executable removed.$(COLOR_RESET)\n"

re: fclean all

run: re $(NAME)
	@echo "Running $(VIOLET)./$(NAME) \"$(ARG)\"$(COLOR_RESET)\n\n"
	@./$(NAME) $(ARG)

norm:
	@curl -L -o "en.norm.pdf" \
	"https://raw.githubusercontent.com/42school/norminette/master/pdf/en.norm.pdf"


################################## RULES FOR TESTING ##################################
$(NAME_DB): $(OBJ_DB) $(LIBFT) $(MLX)
	@$(CC) $(OBJ_DB) $(LDFLAGS) $(LDLIBS) -o $@
	@printf "%b for debugging compiled.\n" "$(GREEN)$@$(COLOR_RESET)"

$(OBJ_DIR_DB)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(dir $@)
	@$(CC) $(CPPFLAGS) $(CFLAGS) $(DB_FLAGS) -c $< -o $@
	@printf "%b created.\n" "$(SUCCESS)$@$(COLOR_RESET)"

$(TEST_DIR):
	@mkdir -p $@
	@printf "%b created.\n" "$(SUCCESS)/$@$(COLOR_RESET)"

print: re $(NAME) $(TEST_DIR)
	@printf "Running $(VIOLET)./$(NAME) $(ARG)$(COLOR_RESET)\n\n"
	@./$(NAME) $(ARG) > $(TEST_DIR)/$(SIM_LOG).txt
	@printf "See simulation logs in \
	$(PATH_COLOR)$(TEST_DIR)/$(SIM_LOG).txt$(COLOR_RESET).\n"

stderr: re $(NAME) $(TEST_DIR)
	@printf "Running $(VIOLET)./$(NAME) $(ARG)$(COLOR_RESET) to check for errors.\n\n"
	@./$(NAME) $(ARG) 2> $(TEST_DIR)/$(STDERR_LOG).txt
	@printf "\nRun concluded. \
	See output in $(PATH_COLOR)$(TEST_DIR)/$(STDERR_LOG).txt$(COLOR_RESET).\n"

db:
	@gdbtui --args ./$(NAME_DB) $(ARG)

valg: $(NAME_DB) $(TEST_DIR)
	@valgrind --track-fds=yes --leak-check=full --show-leak-kinds=all -s \
	--track-origins=yes --log-file=$(TEST_DIR)/$(VALG_LOG).log ./$(NAME_DB) $(ARG)
	@printf "\nValgrind run concluded. \
	See output in $(PATH_COLOR)$(TEST_DIR)/$(VALG_LOG).log$(COLOR_RESET).\n"

hel: $(NAME_DB) $(TEST_DIR)
	@valgrind --tool=helgrind --track-destroy=all -s \
	--log-file=$(TEST_DIR)/$(HELG_LOG).log ./$(NAME_DB) $(ARG)
	@printf "\nHelgrind run concluded. \
	See output in $(PATH_COLOR)$(TEST_DIR)/$(HELG_LOG).log$(COLOR_RESET).\n"

test: tclean print stderr valg hel db

tclean:
	@$(RM) -r $(TEST_DIR)
	@printf "%b for debugging removed.\n" "$(PATH_COLOR)/$(TEST_DIR)$(COLOR_RESET)"
	@$(RM) -r $(OBJ_DIR_DB)
	@$(RM) $(NAME_DB)
	@printf "$(INFO)Debugging executable and object files removed.$(COLOR_RESET)\n"


.PHONY: all clean fclean re run norm print stderr db valg hel test tclean