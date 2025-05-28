CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = cub3d

SRC = src/parser/parse_config.c \
      src/parser/parse_file.c \
      src/parser/parse_map.c \
      src/parser/parse_utils.c \
      src/parser/validate_map.c \
      src/parser/parse_config_helper.c \
      src/parser/validator_helper.c \
      src/utils/errors.c \
      src/graphics/init_mlx.c \
      src/graphics/render.c \
	  src/raycasting/raycaster.c \
	  src/raycasting/raycaster_helpers.c \
	  src/hooks/key_hook.c \
	  src/render/draw_player.c \
	  src/render/draw_walls.c \
	  src/render/draw_wall_helper.c \
      src/main.c

OBJ = $(SRC:.c=.o)
HEADER = includes/cub3d.h

GNL_SRCS = gnl/get_next_line.c gnl/get_next_line_utils.c
GNL_OBJS = $(GNL_SRCS:.c=.o)
GNL_HEADER = gnl/get_next_line.h

LIBFT = lib/libft.a

MLX42_DIR = MLX42
MLX42_LIB = $(MLX42_DIR)/build/libmlx42.a
MLX42_INC = -I$(MLX42_DIR)/include

UNAME := $(shell uname)
ifeq ($(UNAME), Darwin)
	MLX42_FLAGS = -framework Cocoa -framework OpenGL -framework IOKit -framework CoreVideo /mnt/homes/${USER}/.brew/opt/glfw/lib/libglfw3.a
else
	MLX42_FLAGS = -ldl $(MLX42_DIR)/build/_deps/glfw-build/src/libglfw3.a -pthread -lm -lX11
endif

all: $(NAME)

$(NAME): $(OBJ) $(GNL_OBJS) $(LIBFT) $(MLX42_LIB)
	$(CC) $(CFLAGS) $(OBJ) $(GNL_OBJS) -Llib -lft $(MLX42_LIB) $(MLX42_INC) $(MLX42_FLAGS) -o $(NAME)

$(LIBFT):
	make -C lib bonus

$(MLX42_LIB):
	cmake -B $(MLX42_DIR)/build $(MLX42_DIR)
	cmake --build $(MLX42_DIR)/build -j4

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) $(MLX42_INC) -c $< -o $@

$(GNL_OBJS): %.o: %.c $(GNL_HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	make -C lib clean
	rm -f $(OBJ) $(GNL_OBJS)

fclean: clean
	make -C lib fclean
	rm -f $(NAME)

re: fclean all
