#include "ft_header.h"

/* * 文字列から整数(int)に変換する関数。
 * (BSQ特有の仕様に合わせて、マップ1行目の行数を抽出するために調整されています)
 */
int	ft_atoi(char *str)
{
	int	i;
	int	j;
	int	nb;

	i = 0;
	/* 文字列の末尾まで進む */
	while (ft_is_printable(str[i]))
		i++;
	i--;
	j = 0;
	/* 後ろの3文字(空文字、障害物文字、塗りつぶし文字)をスキップするため、iを少し戻す処理 */
	while (str[i] && j < 2)
	{
		i--;
		j++;
	}
	j = 0;
	nb = 0;
	/* 先頭から、数字部分だけを順次パースして整数に変換する */
	while (ft_is_number(str[j]) && j < i)
	{
		nb = nb * 10 + str[j] - '0';
		j++;
	}
	return (nb);
}
