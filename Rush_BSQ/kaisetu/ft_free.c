#include "ft_header.h"

/* * 構造体 t_map 内に動的確保された2次元配列(matrix)を安全に解放する関数 
 */
void	ft_free_map(t_map map)
{
	int	i;

	i = 0;
	/* 各行の文字列を個別に解放 */
	while (map.matrix[i])
	{
		free(map.matrix[i]);
		i++;
	}
	/* 文字列のポインタを格納していた大元の配列を解放 */
	free(map.matrix);
}

/* * 汎用的な文字列の配列(2次元配列)のメモリを解放する関数 
 */
void	ft_free(char **array_map)
{
	int	i;

	i = 0;
	while (array_map[i])
	{
		free(array_map[i]);
		i++;
	}
	free(array_map);
}
