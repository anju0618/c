#include "header.h"
#include <unistd.h>

/*
** 単語（文字列）を標準出力にプリントする関数。
** is_firstフラグを利用し、最初の単語以外の前にはスペース(' ')を出力する。
** 例: "one", " ", "hundred" となるように制御。
*/
void	print_val(char *str, int *is_first)
{
	// 最初に出力する単語でなければ、前にスペースを入れる
	if (!(*is_first))
		write(1, " ", 1);
		
	// 単語を出力
	while (*str)
	{
		write(1, str, 1);
		str++;
	}
	
	// スペース制御用のフラグを折る（以降はスペースが挿入されるようになる）
	*is_first = 0;
}

/*
** 大きい数(100以上)に対する割り算と、結果の再帰的処理を行う関数。
** nb を 辞書のキー(entry.key)で割り、
** 「商」 -> 「単位(hundred等)」 -> 「余り」の順に出力・再帰処理する。
*/
static void	handle_division(char *nb, t_dict entry, t_dict_array array,
		int *first)
{
	char	*q; // 商 (Quotient)
	char	*r; // 余り (Remainder)

	// nb を辞書のキーで割り、商 q と余り r を取得
	q = divmod(nb, entry.key, &r);
	
	// キーが "100" 以上の場合（hundred, thousand, million...）は、
	// 商の部分（例: "2" hundred の "2" の部分）も再帰的に変換して出力する。
	if (is_gte(entry.key, "100"))
		convert_nb(q, array, first);
		
	// 単位（例: "hundred", "thousand" など）を出力
	print_val(entry.value, first);
	
	// 余りが "0" でなければ、余りの部分も再帰的に変換して出力する。
	if (ft_strcmp(r, "0") != 0)
		convert_nb(r, array, first);
		
	// 動的確保された商と余りを解放
	free(q);
	free(r);
}

/*
** 数値文字列(nb)を辞書(array)に基づいて、英語などの単語表現に変換するメインの再帰関数。
** 辞書は大きい順にソートされていることが前提。
*/
void	convert_nb(char *nb, t_dict_array array, int *first)
{
	int	i;

	i = 0;
	// 辞書の中を大きいキーから順に検索していく
	while (i < array.size)
	{
		// 対象の数値(nb)が辞書のキー以上であれば処理を行う
		if (is_gte(nb, array.entries[i].key))
		{
			// 値が完全に一致しており、かつ100未満(0〜90)の場合はそのまま単語を出力して終了
			// 例: nbが "42" でキーが "40" の場合は一致しないのでここはスキップされる
			if (ft_strcmp(nb, array.entries[i].key) == 0
				&& !is_gte(array.entries[i].key, "100"))
			{
				print_val(array.entries[i].value, first);
				return ;
			}
			
			// 一致しない、もしくは100以上の場合は、割り算を用いた分割処理へ
			// 例1: 42 の場合、キー40で見つかり、商1・余り2となる。(単位はforty)
			// 例2: 300 の場合、キー100で見つかり、商3・余り0となる。(単位はhundred)
			handle_division(nb, array.entries[i], array, first);
			return ; // 一度処理したら再帰内で終わるのでreturn
		}
		i++;
	}
}
