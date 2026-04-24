#ifndef HEADER_H
# define HEADER_H

# include <stdlib.h> // malloc, free等のためにインクルード

/*
** 辞書の1エントリ（1行分）を格納する構造体
** 例: "1000: thousand" の場合
** key     = "1000"
** value   = "thousand"
** key_len = 4
*/
typedef struct s_dict
{
	char		*key;     // 数値を文字列として保持するキー
	char		*value;   // キーに対応する文字列表現
	int			key_len;  // キーの文字数（比較・ソート時に頻繁に使うため保持）
}				t_dict;

/*
** 辞書全体を管理する構造体
** entries: t_dictの配列（辞書の全エントリ）
** size:    エントリの総数
*/
typedef struct s_dict_array
{
	t_dict		*entries;
	int			size;
}				t_dict_array;

// ==========================================
// string.c : 基本的な文字列操作関数群
// ==========================================
int				ft_strlen(const char *str);
void			*ft_memset(void *b, int c, int len);
char			*ft_strcpy(char *dest, const char *src);
int				ft_strcmp(const char *s1, const char *s2);
char			*ft_strndup(char *src, int n);

// ==========================================
// getdict.c : 辞書ファイルの読み込みと構造体作成
// ==========================================
int				count_totalsize(int dict);
int				count_row(char *str);
char			*make_fullstr(char *dict_path, int num);
t_dict_array	make_struct(char *dict_path);

// ==========================================
// set_dict.c : 辞書文字列のパースと配列への格納
// ==========================================
char			*get_key_str(char *str, int *i);
char			*get_val_str(char *str, int *i);
int				check_mandatory(t_dict *tab, int size);
int				fill_tab_content(t_dict *tab, char *str, int rows);

// ==========================================
// sort_dict.c : 辞書配列のソート処理
// ==========================================
void			sort_dict(t_dict_array array);
void			swap_dict(t_dict *a, t_dict *b);

// ==========================================
// utils.c : ユーティリティ関数群
// ==========================================
int				is_gte(const char *a, const char *b);
void			strip_leading_zeros(char *str);

// ==========================================
// logic.c : メインの変換・出力ロジック
// ==========================================
void			convert_nb(char *nb, t_dict_array array, int *first);
void			print_val(char *str, int *is_first);

// ==========================================
// char_add.c, char_mul.c, char_div.c : 文字列としての多倍長演算
// ==========================================
char			*add(const char *a, const char *b);
char			*sub(const char *a, const char *b);
char			*mul(const char *a, const char *b);
char			*divmod(const char *a, const char *b, char **remainder_out);

#endif
