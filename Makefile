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
      src/engine/init_game.c \
	  src/engine/dda.c \
	  src/engine/movement.c \
	  src/engine/rayc_setup.c \
	  src/engine/raycast.c \
      src/main.c

BONUS_SRC = src_bonus/parser/parse_config.c \
      src_bonus/parser/parse_file.c \
      src_bonus/parser/parse_map.c \
      src_bonus/parser/parse_utils.c \
      src_bonus/parser/validate_map.c \
      src_bonus/parser/parse_config_helper.c \
      src_bonus/parser/validator_helper.c \
	  src_bonus/utils/clean.c \
      src_bonus/utils/clean_t.c \
	  src_bonus/utils/util.c \
	  src_bonus/utils/color_utils.c \
      src_bonus/engine/init_game.c \
	  src_bonus/engine/dda.c \
	  src_bonus/engine/movement.c \
	  src_bonus/engine/rayc_setup.c \
	  src_bonus/engine/raycast.c \
	  src_bonus/engine/door.c \
	  src_bonus/graphics/mini_map.c \
	  src_bonus/graphics/direction.c \
      src_bonus/main.c

OBJ = $(SRC:.c=.o)
BONUS_OBJ = $(BONUS_SRC:.c=.o)

HEADER_DIR   = includes
HEADER 		 = includes/cub3d.h
BONUS_HEADER = includes/bonus_cub3d.h

GNL_SRCS = gnl/get_next_line.c gnl/get_next_line_utils.c
GNL_OBJS = $(GNL_SRCS:.c=.o)
GNL_HEADER = gnl/get_next_line.h

LIBFT = lib/libft.a

MLX42_DIR = .MLX42
MLX42_LIB = $(MLX42_DIR)/build/libmlx42.a
MLX42_INC = $(MLX42_DIR)/include/MLX42

UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
	MLX42_FLAGS = -framework Cocoa -framework OpenGL -framework IOKit -framework CoreVideo /mnt/homes/${USER}/.brew/opt/glfw/lib/libglfw3.a
else
	MLX42_FLAGS = -ldl $(MLX42_DIR)/build/_deps/glfw-build/src/libglfw3.a -pthread -lm -lX11
endif

all: $(NAME)

bonus: $(BONUS_NAME)

$(NAME): $(OBJ) $(GNL_OBJS) $(LIBFT) $(MLX42_LIB)
	$(CC) $(CFLAGS) $(OBJ) $(GNL_OBJS) -Llib -lft $(MLX42_LIB) $(MLX42_FLAGS) -o $(NAME)

$(BONUS_NAME): $(BONUS_OBJ) $(GNL_OBJS) $(LIBFT) $(MLX42_LIB)
	$(CC) $(CFLAGS) $(BONUS_OBJ) $(GNL_OBJS) -Llib -lft $(MLX42_LIB) $(MLX42_FLAGS) -o $(BONUS_NAME)

$(LIBFT):
	make -C lib bonus

$(MLX42_LIB):
	cmake -B $(MLX42_DIR)/build $(MLX42_DIR)
	cmake --build $(MLX42_DIR)/build -j4

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -I$(MLX42_INC) -I$(HEADER_DIR) -c $< -o $@

$(BONUS_OBJ): %.o: %.c $(BONUS_HEADER)
	$(CC) $(CFLAGS) -I$(MLX42_INC) -I$(HEADER_DIR) -c $< -o $@

$(GNL_OBJS): %.o: %.c $(GNL_HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	make -C lib clean
	rm -f $(OBJ) $(BONUS_OBJ) $(GNL_OBJS)

fclean: clean
	make -C lib fclean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all
