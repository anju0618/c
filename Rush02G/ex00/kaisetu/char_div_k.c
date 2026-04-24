#include "header.h"

/*
** [除算の内部処理] 現在着目している部分(current)から、割る数(b)が何回引けるかをカウントする。
** この引けた回数が、商の1桁(0〜9)となる。
*/
static char	div_get_digit(char *current, const char *b)
{
	char	digit;
	char	*temp;

	digit = 0;
	// current が b 以上の間、引き算を繰り返す
	while (is_gte(current, b))
	{
		temp = sub(current, b);
		if (!temp)
			break ;
		ft_strcpy(current, temp); // 引いた結果をcurrentに上書き
		free(temp);
		digit++; // 引けた回数をカウント
	}
	return (digit); // 0〜9の数値（文字ではない）を返す
}

/*
** [除算の内部処理] 筆算のように、aを上から1桁ずつ下ろしてきて割り算を行う。
** current(現在の余り + 下ろしてきた1桁)を作って、bで割った商をquot_tempに書き込んでいく。
*/
static void	div_fill_quot(char *current, char *quot_temp,
				const char *a, const char *b)
{
	int	len_a;
	int	current_len;
	int	i;

	len_a = ft_strlen(a);
	i = 0;
	while (i < len_a)
	{
		current_len = ft_strlen(current);
		current[current_len] = a[i];         // aから1桁下ろしてくる
		current[current_len + 1] = '\0';
		strip_leading_zeros(current);        // 0を取り除く(05 -> 5)
		
		// 割る処理を行い、結果の数字を文字('0'〜'9')にしてquot_tempに格納
		quot_temp[i] = '0' + div_get_digit(current, b);
		i++;
	}
	quot_temp[len_a] = '\0';
}

/*
** 計算して得られた商の文字列(quot_temp)から、先頭の余分なゼロを取り除いて
** 最終的な文字列として返す。
*/
static char	*div_make_quot(char *quot_temp, int length)
{
	char	*quotient;

	quotient = malloc(length + 1);
	if (!quotient)
		return (NULL);
	ft_strcpy(quotient, quot_temp);
	strip_leading_zeros(quotient); // 004 -> 4 のようにする
	return (quotient);
}

/*
** 除算の最終的な「余り(current)」を動的メモリに確保して返す。
** 空文字になっていれば "0" を返す。
*/
static char	*make_remainder(const char *current)
{
	char	*remainder;
	int		length;

	// 余りが空の場合は、文字列 "0" を生成
	if (*current == '\0')
	{
		remainder = malloc(2);
		if (!remainder)
			return (NULL);
		remainder[0] = '0';
		remainder[1] = '\0';
		return (remainder);
	}
	// そうでなければ、currentをそのままコピー
	length = ft_strlen(current);
	remainder = malloc(length + 1);
	if (!remainder)
		return (NULL);
	ft_strcpy(remainder, current);
	return (remainder);
}

/*
** 文字列 a を b で割り、商(戻り値)と余り(remainder_out)を文字列で返す関数。
** Pythonの divmod(a, b) に相当する。
*/
char	*divmod(const char *a, const char *b, char **remainder_out)
{
	int		len_a;
	char	*current;    // 筆算で計算中の「今着目している部分」兼「余り」
	char	*quot_temp;  // ゼロ埋めされた商の一時バッファ
	char	*quotient;   // 最終的な商

	len_a = ft_strlen(a);
	current = malloc(len_a + 2);
	if (current)
		ft_memset(current, 0, len_a + 2);
	quot_temp = malloc(len_a + 1);
	
	if (!current || !quot_temp)
	{
		free(current);
		free(quot_temp);
		return (NULL);
	}
	
	div_fill_quot(current, quot_temp, a, b); // 実際の割り算を実行
	quotient = div_make_quot(quot_temp, len_a); // 商のフォーマットを整える
	free(quot_temp);
	
	// remainder_out が NULLでなければ、そこに余りの文字列へのポインタを格納
	if (remainder_out)
		*remainder_out = make_remainder(current);
	free(current);
	
	return (quotient); // 商を返す
}
