#include "header.h"

/*
** [乗算の内部処理] a 全体に対して、b のある1桁(digit_b)を掛けるループ。
** 筆算の1行分に相当。すでにbufferに入っている値と足し合わせながら計算する。
*/
static int	mul_prod_loop(char *buffer, const char *a, int base_pos,
		char digit_b)
{
	int	len_a;
	int	carry;
	int	j;

	len_a = ft_strlen(a);
	carry = 0;
	j = 0;
	// a の右端の桁から順に掛け算を行う
	while (j < len_a)
	{
		// aの1桁 × bの1桁 + bufferの現在値 + 繰り上がり
		carry += (a[len_a - 1 - j] - '0') * digit_b + (buffer[base_pos - j]
				- '0');
		buffer[base_pos - j] = (carry % 10) + '0'; // 1の位を格納
		carry = carry / 10;                        // 新しい繰り上がり
		j++;
	}
	return (carry); // 計算終了後に残った繰り上がりを返す
}

/*
** [乗算の内部処理] mul_prod_loop で残った繰り上がりを、上の桁へ足し込んでいく関数。
*/
static void	mul_carry_loop(char *buffer, int pos, int carry)
{
	int	sum;

	// 繰り上がりがなくなるか、バッファの先頭に到達するまでループ
	while (carry > 0 && pos >= 0)
	{
		sum = buffer[pos] - '0' + carry;
		carry = sum / 10;
		buffer[pos] = (sum % 10) + '0';
		pos--;
	}
}

/*
** 文字列としての数値 a と b を掛け算し、結果を新たな文字列(malloc)で返す関数。
** 小学校で習う筆算のアルゴリズムを文字列上でシミュレートしている。
*/
char	*mul(const char *a, const char *b)
{
	int		len_a;
	int		len_b;
	char	*buffer;
	char	digit_b;
	int		i;

	len_a = ft_strlen(a);
	len_b = ft_strlen(b);
	
	// 乗算結果の最大桁数は、aの桁数 + bの桁数 となる
	buffer = malloc(len_a + len_b + 1);
	if (!buffer)
		return (NULL);
	ft_memset(buffer, '0', len_a + len_b); // 全て '0' で初期化
	buffer[len_a + len_b] = '\0';
	
	i = 0;
	// b の下の桁（右端）から1桁ずつ処理
	while (i < len_b)
	{
		digit_b = b[len_b - 1 - i] - '0';
		
		// mul_prod_loop で掛け算+加算を行い、その結果発生した繰り上がりを mul_carry_loop で処理
		mul_carry_loop(buffer, (len_a + len_b - 1) - i - len_a,
			mul_prod_loop(buffer, a, (len_a + len_b - 1) - i, digit_b));
		i++;
	}
	// 結果の先頭に余分なゼロがあれば除去（例: 025 -> 25）
	strip_leading_zeros(buffer);
	return (buffer);
}
