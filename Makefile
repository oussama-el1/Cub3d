CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = cub3d
BONUS_NAME = cub3d_bonus

SRC = src/parser/parse_config.c \
      src/parser/parse_file.c \
      src/parser/parse_map.c \
      src/parser/parse_utils.c \
      src/parser/validate_map.c \
      src/parser/parse_config_helper.c \
      src/parser/validator_helper.c \
	  src/utils/clean.c \
      src/utils/clean_t.c \
	  src/utils/util.c \
	  src/utils/color_utils.c \
	  src/utils/time.c \
      src/engine/init_game.c \
	  src/engine/dda.c \
	  src/engine/movement.c \
	  src/engine/movement_helper.c \
	  src/engine/rayc_setup.c \
	  src/engine/raycast.c \
      src/main.c

BONUS_SRC = srcs_bonus/parser_bonus/parse_config.c \
      srcs_bonus/parser_bonus/parse_file.c \
      srcs_bonus/parser_bonus/parse_map.c \
      srcs_bonus/parser_bonus/parse_helpers.c \
      srcs_bonus/parser_bonus/parse_utils.c \
      srcs_bonus/parser_bonus/validate_map.c \
      srcs_bonus/parser_bonus/parse_config_helper.c \
      srcs_bonus/parser_bonus/validator_helper.c \
	  srcs_bonus/utils_bonus/clean.c \
      srcs_bonus/utils_bonus/clean_t.c \
	  srcs_bonus/utils_bonus/util.c \
	  srcs_bonus/utils_bonus/color_utils.c \
	  srcs_bonus/utils_bonus/time_bonus.c \
	  srcs_bonus/utils_bonus/load_gun_utils.c \
      srcs_bonus/engine_bonus/init_game.c \
	  srcs_bonus/engine_bonus/dda.c \
	  srcs_bonus/engine_bonus/movement.c \
	  srcs_bonus/engine_bonus/movement_helper.c \
	  srcs_bonus/engine_bonus/rayc_setup.c \
	  srcs_bonus/engine_bonus/raycast.c \
	  srcs_bonus/engine_bonus/door.c \
	  srcs_bonus/graphics_bonus/mini_map.c \
	  srcs_bonus/graphics_bonus/direction.c \
	  srcs_bonus/animations_bonus/gun_bonus.c \
      srcs_bonus/main_bonus.c

OBJ_DIR = objs
OBJ     = $(SRC:%.c=$(OBJ_DIR)/%.o)

OBJ_BONUS_DIR = objs_bonus
OBJ_BONUS     = $(BONUS_SRC:%.c=$(OBJ_BONUS_DIR)/%.o)

INCLUDE_DIR  = includes
HEADER		 = $(INCLUDE_DIR)/cub3d.h
HEADER_BONUS = $(INCLUDE_DIR)/bonus_cub3d.h

GNL_SRCS   = gnl/get_next_line.c gnl/get_next_line_utils.c
GNL_OBJS   = $(GNL_SRCS:.c=.o)
GNL_HEADER = gnl/get_next_line.h

LIBFT = lib/libft.a

MLX42_DIR = .MLX42
MLX42_LIB = $(MLX42_DIR)/build/libmlx42.a
MLX42_INC = $(MLX42_DIR)/include/MLX42

UNAME := $(shell uname)

ifeq ($(UNAME), Darwin)
	MLX42_FLAGS = -framework Cocoa -framework OpenGL -framework IOKit -framework CoreVideo /mnt/homes/${USER}/.brew/opt/glfw/lib/libglfw3.a
else
	GLFW_LIB = $(MLX42_DIR)/build/_deps/glfw-build/src/libglfw3.a
	# MLX42 downloads GLFW unless it is installed; link whichever exists
	MLX42_FLAGS = -ldl `test -f $(GLFW_LIB) && echo $(GLFW_LIB) || echo -lglfw` -pthread -lm -lX11
endif

all: $(NAME)

$(NAME): $(OBJ) $(GNL_OBJS) $(LIBFT) $(MLX42_LIB)
	$(CC) $(CFLAGS) $(OBJ) $(GNL_OBJS) -Llib -lft $(MLX42_LIB) $(MLX42_FLAGS) -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(OBJ_BONUS) $(GNL_OBJS) $(LIBFT) $(MLX42_LIB)
	$(CC) $(CFLAGS) $(OBJ_BONUS) $(GNL_OBJS) -Llib -lft $(MLX42_LIB) $(MLX42_FLAGS) -o $@

$(LIBFT):
	make -C lib bonus

$(MLX42_LIB):
	cmake -B $(MLX42_DIR)/build $(MLX42_DIR)
	cmake --build $(MLX42_DIR)/build -j4

$(OBJ_DIR)/%.o: %.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(MLX42_INC) -I$(INCLUDE_DIR) -c $< -o $@

$(OBJ_BONUS_DIR)/%.o: %.c $(HEADER_BONUS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(MLX42_INC) -I$(INCLUDE_DIR) -c $< -o $@

$(OBJ_DIR)/%.o: %.c $(GNL_HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	make -C lib clean
	rm -rf $(OBJ_DIR) $(OBJ_BONUS_DIR)

fclean: clean
	make -C lib fclean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all
