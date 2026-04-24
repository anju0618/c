#include "ft_header.h"

/* * 文字列の配列(2次元配列)を、新しくメモリを確保してディープコピーする関数。
 * マップデータの複製を作るために使用します。
 */
char	**ft_copy(char **array_map)
{
	char	**new_array;
	int		i;
	int		array_len;

	i = 0;
	array_len = 0;
	/* 元の配列の要素数(行数)をカウント */
	while (array_map[array_len])
		array_len++;
		
	/* 行のポインタ配列のメモリを確保 (+1は終端のNULLポインタ用) */
	new_array = malloc(sizeof(char *) * (array_len + 1));
	
	/* 各行の文字列を複製(ft_strdup)して、新しい配列に格納していく */
	while (array_map[i])
	{
		new_array[i] = ft_strdup(array_map[i]);
		i++;
	}
	new_array[array_len] = 0; /* 終端記号をセット */
	return (new_array);
}
