#ifndef FT_HEADER_H
# define FT_HEADER_H
# include "ft_struct.h"
# include <unistd.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <stdio.h>

/* 標準入力から読み込む際の最大バッファサイズ */
# define BUFFER_STDIN	1000000000

/* 全体制御・初期化関連 */
void		ft_error(void);
void		ft_error_map(void);
void		ft_exit(void);
int			ft_init(int argc, char *argv);
char		**ft_split(char *str);

/* マップ情報取得関連 */
t_map		ft_get_map(int argc, char *argv);

/* マップの妥当性検証関連 */
int			ft_is_map_valid(char **array_map, t_map map);
int			ft_check_map_line_value(char **array_map, t_map map);
int			ft_check_map_line_len(char **array_map);

/* アルゴリズム（ソルバー）関連 */
t_map		ft_solver(t_map map);
t_square	find_square(t_map map, t_square square, int x_start, int y_start);
int			square_size(t_square square);
int			check_square(t_map map, t_square square);
t_map		fill_square(t_map map, t_square square);

/* 行列サイズ取得関連 */
int			x_size(char **matrix);
int			y_size(char **matrix);

/* メモリ解放関連 */
void		ft_free(char **dict);
void		ft_free_map(t_map map);

/* ファイル入出力・操作関連 */
char		**ft_read_file(char *dictpath);
char		**ft_read_stdin(void);
int			ft_get_file_size(char *dictpath, int *file);

/* 文字列操作・出力等の便利ツール */
int			ft_strlen(char *str);
int			ft_strprintable_len(char *str);
char		*ft_strdup(char *src);
int			ft_atoi(char *str);
char		**ft_copy(char **array_map);
void		ft_putstr(char *str);
void		ft_putchar(char c);

/* 文字の条件判定用関数群 */
int			ft_is_printable(char c);
int			ft_is_number(char c);
int			ft_is_whitespace(char c);

#endif
