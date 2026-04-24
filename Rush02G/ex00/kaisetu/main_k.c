#include "header.h"
#include <unistd.h>

/*
** 入力された文字列が正の整数（数字のみ）かどうかを判定する関数。
** 戻り値: 1(エラー・無効), 0(正常・有効)
*/
static int	is_invalid(char *str)
{
	int	i;

	i = 0;
	// NULLチェックおよび空文字チェック
	if (!str || str[0] == '\0')
		return (1);
	// 全ての文字が '0' から '9' の間であるか確認
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (1);
		i++;
	}
	return (0);
}

/*
** 辞書データを格納するために確保した全ての動的メモリ(malloc)を解放する関数。
** プログラム終了前にメモリリークを防ぐために呼び出す。
*/
static void	free_all(t_dict_array array)
{
	int	i;

	i = 0;
	while (i < array.size)
	{
		// 各エントリのkeyとvalueの文字列を解放
		free(array.entries[i].key);
		free(array.entries[i].value);
		i++;
	}
	// エントリの配列自体を解放
	free(array.entries);
}

/*
** プログラムの主要なフローを制御する関数。
** 辞書の読み込み -> ソート -> 数値の変換と出力 -> メモリ解放 を行う。
*/
static void	process_rush(char *nb, char *dict_path)
{
	t_dict_array	array;
	int				first;

	first = 1; // 最初の単語かどうかを判定するフラグ（空白制御に使用）
	
	// 辞書ファイルを読み込み、構造体配列を作成
	array = make_struct(dict_path);
	if (!array.entries) // 辞書の作成に失敗した場合
	{
		write(1, "Dict Error\n", 11);
		return ;
	}
	
	// 辞書の中身を降順（桁数が多い順、値が大きい順）にソートする
	sort_dict(array);
	
	// 変換対象の数値(nb)を辞書に基づいて再帰的に変換し出力
	convert_nb(nb, array, &first);
	write(1, "\n", 1);
	
	// 使用した辞書のメモリを全て解放
	free_all(array);
}

/*
** エントリーポイント。引数の処理と初期チェックを行う。
*/
int	main(int argc, char **argv)
{
	char	*nb;
	char	*dict_path;

	nb = NULL;
	dict_path = "numbers.dict"; // デフォルトの辞書ファイル名

	// コマンドライン引数の解析
	if (argc == 2)
		nb = argv[1]; // 引数が1つの場合は、変換する数値として扱う
	else if (argc == 3)
	{
		dict_path = argv[1]; // 引数が2つの場合は、辞書パスと数値として扱う
		nb = argv[2];
	}
	
	// 引数が不正、または数値が数字のみで構成されていない場合はエラー
	if (!nb || is_invalid(nb))
	{
		write(1, "Error\n", 6);
		return (1);
	}
	
	// 入力された数値の先頭にある余分なゼロを取り除く（例: "0042" -> "42"）
	strip_leading_zeros(nb);
	
	// 主要処理へ移行
	process_rush(nb, dict_path);
	
	return (0);
}
