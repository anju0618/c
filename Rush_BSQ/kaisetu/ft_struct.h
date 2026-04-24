#ifndef FT_STRUCT_H
# define FT_STRUCT_H

/* * マップの情報を保持する構造体
 * empty: 空のマスを表す文字
 * obs: 障害物を表す文字
 * full: 正方形を塗りつぶすための文字
 * matrix: マップ本体の2次元配列（文字列の配列）
 * is_valid: マップが有効かどうかを示すフラグ（1:有効, 0:無効, -1:読み込みエラー）
 */
typedef struct s_map
{
	char	empty;
	char	obs;
	char	full;
	char	**matrix;
	int		is_valid;
}	t_map;

/* * 見つけた正方形の座標情報を保持する構造体
 * x_start, y_start: 正方形の左上の座標
 * x_end, y_end: 正方形の右下の座標
 */
typedef struct s_square
{
	int	x_start;
	int	y_start;
	int	x_end;
	int	y_end;
}	t_square;

#endif
