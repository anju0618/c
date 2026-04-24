#include "header.h"

/*
** 文字列として表現された数値aとbを比較し、aがb以上(Greater Than or Equal)かどうかを判定。
** (a >= b) なら 1 を、(a < b) なら 0 を返す。
*/
int	is_gte(const char *a, const char *b)
{
	int	len_a;
	int	len_b;

	len_a = ft_strlen((char *)a);
	len_b = ft_strlen((char *)b);
	
	// 桁数が多ければ、値としても絶対的に大きい
	if (len_a > len_b)
		return (1);
	// 桁数が少なければ、値としても絶対的に小さい
	if (len_a < len_b)
		return (0);
		
	// 桁数が同じ場合は先頭から文字(アスキーコード)として比較
	return (ft_strcmp((char *)a, (char *)b) >= 0);
}

/*
** 文字列の先頭にある余分な '0' を取り除く関数。
** 例: "00123" -> "123",  "000" -> "0"
** 同じバッファ内で左詰めを行う。
*/
void	strip_leading_zeros(char *str)
{
	int	i;
	int	j;

	i = 0;
	// 連続する '0' をカウントする。ただし文字列が "0" 単体の場合は消さないため i+1 を確認。
	while (str[i] == '0' && str[i + 1] != '\0')
		i++;
		
	// 先頭に削るべき '0' がない場合は何もしない
	if (i == 0)
		return ;
		
	// '0'以外の文字から終端までを先頭に詰めてコピー
	j = 0;
	while (str[i])
	{
		str[j] = str[i];
		i++;
		j++;
	}
	str[j] = '\0';
}
