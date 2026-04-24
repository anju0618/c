#include "ft_header.h"

/* 標準エラー出力に一般的なエラーメッセージを出力する関数 */
void	ft_error(void)
{
	write (2, "Error\n", 6);
}

/* 標準エラー出力にマップ関連のエラーメッセージを出力する関数 */
void	ft_error_map(void)
{
	write (2, "map error\n", 10);
}

/* マップエラーを出力してプログラムを強制終了させる関数 */
void	ft_exit(void)
{
	ft_error_map();
	exit(1);
}

/* * プログラムのエントリーポイント
 * コマンドライン引数で渡された複数のマップファイルを順番に処理します。
 * 引数がない場合は標準入力からマップを読み込みます。
 */
int	main(int argc, char **argv)
{
	int	i;

	i = 0;
	argc--; // プログラム名自体(argv[0])をカウントから外す
	argv++; // ポインタを進めて引数の最初(argv[1])を指すようにする
	
	/* 引数で指定されたファイルを1つずつ処理するループ */
	while (i < argc)
	{
		ft_init(argc, argv[i]);
		/* 最後のファイル以外は、出力の間に改行を入れる */
		if (i < argc - 1)
			ft_putchar('\n');
		i++;
	}
	/* 引数が無かった場合（標準入力から読み込む場合）の処理 */
	if (!argc)
	{
		ft_init(argc, argv[i]);
	}
	return (0);
}
