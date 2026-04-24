#include "ft_header.h"

/* * 一般的な文字列の長さ(文字数)を計算する関数 
 */
int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

/* * 文字列の先頭から続く「印字可能文字」の長さを計算する関数。
 * (マップの行の長さを改行文字等を除外して正確に測るために使用)
 */
int	ft_strprintable_len(char *str)
{
	int	i;

	i = 0;
	while (str[i] && ft_is_printable(str[i]))
		i++;
	return (i);
}
