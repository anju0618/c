#include "header.h"

/*
** [加算の内部処理] 下の桁（右端）から順に足し算を行い、一時バッファ(temp)に保存する。
** tempには計算結果が「逆順」に格納されることに注意。
*/
static void	add_fill_temp(const char *a, const char *b, char *temp, int max_len)
{
	int	len_a;
	int	len_b;
	int	carry; // 繰り上がり
	int	i;
	int	sum;

	len_a = ft_strlen(a);
	len_b = ft_strlen(b);
	carry = 0;
	i = 0;
	// 最大桁数まで、もしくは繰り上がりがある限りループ
	while (i <= max_len)
	{
		sum = carry;
		if (i < len_a) // aの文字がまだあれば足す（右端からアクセス）
			sum += a[len_a - 1 - i] - '0';
		if (i < len_b) // bの文字がまだあれば足す
			sum += b[len_b - 1 - i] - '0';
			
		carry = (sum >= 10); // 10以上なら繰り上がり発生
		temp[i] = (sum % 10) + '0'; // 1の位を文字に変換して格納
		i++;
	}
	temp[i] = '\0';
}

/*
** [減算の内部処理] a - b を行い、結果を逆順にtempに格納する。（a >= b である前提）
*/
static void	sub_fill_temp(const char *a, const char *b, char *temp)
{
	int	len_a;
	int	len_b;
	int	borrow; // 繰り下がり（借り）
	int	i;
	int	diff;

	len_a = ft_strlen(a);
	len_b = ft_strlen(b);
	borrow = 0;
	i = 0;
	while (i < len_a)
	{
		diff = a[len_a - 1 - i] - '0' - borrow;
		if (i < len_b)
			diff -= b[len_b - 1 - i] - '0';
			
		borrow = (diff < 0); // マイナスになれば隣の桁から借りる
		if (diff < 0)
			diff += 10;      // 借りてきた分(+10)を足して正の数にする
		temp[i] = diff + '0';
		i++;
	}
	temp[len_a] = '\0';
}

/*
** 文字列を逆順にコピーする関数。
** 加算・減算の内部処理で逆順に格納された結果を、正しい順序に戻すために使用。
*/
static void	reverse_into(const char *src, char *dst, int length)
{
	int	i;

	i = 0;
	while (i < length)
	{
		dst[i] = src[length - 1 - i];
		i++;
	}
	dst[length] = '\0';
}

/*
** 文字列としての数値 a と b を加算し、結果を新たな文字列(malloc)で返す。
*/
char	*add(const char *a, const char *b)
{
	int		len_a;
	int		len_b;
	int		max_len;
	char	*temp;
	char	*result;

	len_a = ft_strlen(a);
	len_b = ft_strlen(b);
	max_len = len_a;
	if (len_b > len_a)
		max_len = len_b;
		
	// 結果格納用に、最大桁数 + 繰り上がり分1桁 + NULL終端 のメモリを確保
	temp = malloc(max_len + 2);
	result = malloc(max_len + 2);
	if (!temp || !result)
	{
		free(temp);
		free(result);
		return (NULL);
	}
	
	add_fill_temp(a, b, temp, max_len);
	reverse_into(temp, result, max_len + 1); // 逆順だったものを正順に戻す
	free(temp);
	strip_leading_zeros(result); // 余分なゼロ(例えば繰り上がりが無かった場合の先頭の0)を除去
	return (result);
}

/*
** 文字列としての数値 a から b を減算し、結果を新たな文字列で返す。(a >= b が前提)
*/
char	*sub(const char *a, const char *b)
{
	int		len_a;
	char	*temp;
	char	*result;

	len_a = ft_strlen(a); // aの方が大きい前提なのでaの長さが最大桁
	temp = malloc(len_a + 1);
	result = malloc(len_a + 1);
	if (!temp || !result)
	{
		free(temp);
		free(result);
		return (NULL);
	}
	
	sub_fill_temp(a, b, temp);
	reverse_into(temp, result, len_a);
	free(temp);
	strip_leading_zeros(result); // 0045 のような結果を 45 に直す
	return (result);
}
