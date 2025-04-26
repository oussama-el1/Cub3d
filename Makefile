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
	  src/main.c

OBJ = $(SRC:.c=.o)
HEADER = includes/cub3d.h

MLX42_DIR = MLX42
MLX42_LIB = $(MLX42_DIR)/build/libmlx42.a
MLX42_INC = -I$(MLX42_DIR)/include
MLX42_FLAGS = -ldl $(MLX42_DIR)/build/_deps/glfw-build/src/libglfw3.a -pthread -lm

GNL_SRCS = gnl/get_next_line.c gnl/get_next_line_utils.c
GNL_OBJS = $(GNL_SRCS:.c=.o)
GNL_HEADER = gnl/get_next_line.h

LIBFT = libft/libft.a

all: $(NAME)

bonus: all

$(NAME): $(OBJ) $(GNL_OBJS) $(LIBFT)
	$(CC) $(OBJ) $(GNL_OBJS) -Llibft -lft -o $(NAME)

$(NAME): $(OBJ) $(GNL_OBJS) $(LIBFT) $(MLX42_LIB)
	$(CC) $(CFLAGS) $(OBJ) $(GNL_OBJS) -Llibft -lft $(MLX42_LIB) $(MLX42_INC) $(MLX42_FLAGS) -o $(NAME)


$(LIBFT):
	make -C libft bonus

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ): %.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

$(GNL_OBJS): %.o: %.c $(GNL_HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

$(MLX42_LIB):
	cmake -B $(MLX42_DIR)/build $(MLX42_DIR)
	cmake --build $(MLX42_DIR)/build -j4

clean:
	make -C libft clean
	rm -f $(OBJ) $(GNL_OBJS)

fclean: clean
	make -C libft fclean
	rm -f $(NAME)

re: fclean all