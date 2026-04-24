#include "header.h"

/*
** t_dict構造体の要素（キーと値のペア）を入れ替える関数。
*/
void	swap_dict(t_dict *a, t_dict *b)
{
	t_dict	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

/*
** 要素aと要素bを比較し、入れ替えるべきかどうかを判定する関数。
** 目的：辞書を「値の大きい順（降順）」に並べるため。
** なぜ降順か：変換ロジックで「1000」「100」など大きい数から順に割り算を試行するため。
*/
static int	needs_swap(t_dict a, t_dict b)
{
	// aの方が桁数が少なければ、bの方が大きいので入れ替えが必要(1)
	if (a.key_len < b.key_len)
		return (1);
	// 桁数が同じ場合、文字列として比較(strcmp)。aの方が小さければ入れ替えが必要
	if (a.key_len == b.key_len && ft_strcmp(a.key, b.key) < 0)
		return (1);
	return (0);
}

/*
** 辞書配列全体をバブルソートで並び替える関数。
*/
void	sort_dict(t_dict_array array)
{
	int	i;
	int	j;

	i = 0;
	// シンプルなバブルソートアルゴリズム
	while (i < array.size - 1)
	{
		j = 0;
		while (j < array.size - 1 - i)
		{
			if (needs_swap(array.entries[j], array.entries[j + 1]))
			{
				swap_dict(&array.entries[j], &array.entries[j + 1]);
			}
			j++;
		}
		i++;
	}
}
