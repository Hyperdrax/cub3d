NAME		:= cub3D
CC			:= cc
CFLAGS		:= -Wall -Wextra -Werror

MLX_DIR		:= lib/MLX42
MLX_LIB		:= $(MLX_DIR)/build/libmlx42.a
MLX_REPO	:= https://github.com/codam-coding-college/MLX42.git

INCLUDES	:= -I include -I $(MLX_DIR)/include
LIBS		:= $(MLX_LIB) -ldl -lglfw -pthread -lm

SRC_DIR		:= src
OBJ_DIR		:= obj
SRCS		:= main.c map.c player.c raycast.c render.c hooks.c utils.c move.c
OBJS		:= $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(MLX_LIB) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c include/cub3d.h | $(MLX_DIR)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(MLX_DIR):
	git clone --depth 1 $(MLX_REPO) $(MLX_DIR)

$(MLX_LIB): | $(MLX_DIR)
	cmake -S $(MLX_DIR) -B $(MLX_DIR)/build
	cmake --build $(MLX_DIR)/build -j4

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
