/* * 2次元配列(マップ)の行数（縦のサイズ）を返す関数 
 */
int	x_size(char **matrix)
{
	int	size;

	size = 0;
	/* NULLポインタに当たるまで行数をカウント */
	while (matrix[size])
		size++;
	return (size);
}

/* * 2次元配列(マップ)の列数（横のサイズ）を返す関数 
 * ※すべての行の長さが同じであることを前提として、1行目の長さを測ります。
 */
int	y_size(char **matrix)
{
	int	size;

	size = 0;
	/* 1行目の文字列の終端(NULL文字)に当たるまで列数をカウント */
	while (matrix[0][size])
		size++;
	return (size);
}
