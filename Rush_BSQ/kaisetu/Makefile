# 出力する実行ファイル名
NAME = bsq

# コンパイラ指定
CC = cc

# コンパイルオプション (42の標準ルールに準拠)
CFLAGS = -Wall -Wextra -Werror

# コンパイル対象のソースファイル一覧
SRCS = ft_atoi.c \
       ft_check_map.c \
       ft_condition.c \
       ft_copy.c \
       ft_free.c \
       ft_get_map.c \
       ft_init.c \
       main.c \
       ft_manage_file.c \
       ft_matrix_size.c \
       ft_putchar.c \
       ft_putstr.c \
       ft_solver.c \
       ft_split.c \
       ft_strdup.c \
       ft_strlen.c

# ソースファイルから生成されるオブジェクトファイル(.o)の一覧
OBJS = $(SRCS:.c=.o)

# デフォルトのターゲット。実行ファイルを生成する
all: $(NAME)

# 実行ファイルのリンク処理
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

# 中間生成物(オブジェクトファイル)を削除するターゲット
clean:
	rm -f $(OBJS)

# 実行ファイルも含め、生成物を完全に削除するターゲット
fclean: clean
	rm -f $(NAME)

# 最初から完全に再ビルドするターゲット
re: fclean all

# ファイルと同名のターゲットの競合を防ぐための設定
.PHONY: all clean fclean re
