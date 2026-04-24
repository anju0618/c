#include "header.h"
#include <fcntl.h>
#include <unistd.h>

/*
** ファイル全体のバイト数を計測する関数。
** 辞書ファイルの中身を一度にmallocで確保するため、まず合計サイズを調べる。
*/
int	count_totalsize(int dict)
{
	char	temp[1000];
	int		temp_size;
	int		total_size;

	total_size = 0;
	// 1000バイトずつ読み込んでサイズを加算していく
	temp_size = read(dict, temp, 1000);
	while (temp_size > 0)
	{
		total_size += temp_size;
		temp_size = read(dict, temp, 1000);
	}
	// 読み込みエラーが発生した場合は-1を返す
	if (temp_size == -1)
		return (-1);
	return (total_size);
}

/*
** 読み込んだ辞書の文字列から、フォーマットに適合する有効な行数を数える関数。
** 例: "10 : ten" のような [数字][スペース]:[文字列] の形式を検証しつつカウント。
*/
int	count_row(char *str)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == '\n') // 空行などはスキップ
		{
			i++;
			continue ;
		}
		// 行の先頭が数字でなければ無効な行フォーマット（Dict Errorの対象）
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		// 数字部分を読み飛ばす
		while (str[i] >= '0' && str[i] <= '9')
			i++;
		// 数字とコロンの間のスペースを読み飛ばす
		while (str[i] == ' ')
			i++;
		// コロンがなければエラー
		if (str[i++] != ':')
			return (-1);
		
		// 形式が正しければ行数をカウントアップ
		count++;
		
		// 改行まで読み飛ばして次の行へ
		while (str[i] && str[i] != '\n')
			i++;
	}
	return (count);
}

/*
** 辞書ファイルを再度開き、必要なサイズ分のメモリを確保して、
** ファイル全体を一つの文字列(char *)として読み込む関数。
*/
char	*make_fullstr(char *dict_path, int num)
{
	char	*str;
	int		res;
	int		dict;

	dict = open(dict_path, O_RDONLY);
	if (dict == -1)
		return (NULL);
	// 合計サイズ + NULL終端文字分のメモリを確保
	str = (char *)malloc(sizeof(char) * (num + 1));
	if (str == NULL)
		return (NULL);
	
	// ファイル全体を一気に読み込む
	res = read(dict, str, num);
	close(dict);
	
	if (res == -1)
	{
		free(str);
		return (NULL);
	}
	str[res] = '\0'; // 文字列の終端をセット
	return (str);
}

/*
** 辞書ファイルを開いてサイズを取得し、安全に閉じるまでの処理をまとめたラッパー関数。
*/
static int	get_dict_size(char *path)
{
	int	fd;
	int	size;

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (-1);
	size = count_totalsize(fd);
	if (close(fd) == -1)
		return (-1);
	return (size);
}

/*
** 辞書ファイルから最終的な t_dict_array (辞書配列構造体) を作成するメイン関数。
*/
t_dict_array	make_struct(char *dict_path)
{
	int				wordscount;
	char			*fullstr;
	t_dict_array	array;

	array.entries = NULL;
	array.size = 0;
	
	// 1. ファイルサイズを取得
	wordscount = get_dict_size(dict_path);
	// 2. ファイル全体を文字列として取得
	fullstr = make_fullstr(dict_path, wordscount);
	
	if (wordscount == -1 || !fullstr)
		return (array);
	
	// 3. 有効な行数（エントリ数）をカウント
	array.size = count_row(fullstr);
	if (array.size != -1)
	{
		// 行数分の構造体配列をmallocで確保
		array.entries = (t_dict *)malloc(sizeof(t_dict) * (array.size + 1));
		
		// 4. 文字列からパースして配列にデータを詰める(fill_tab_content)
		if (array.entries && fill_tab_content(array.entries, fullstr,
				array.size))
		{
			free(fullstr); // 使い終わった全体の文字列は解放
			return (array);
		}
		// パースに失敗した場合は確保したメモリを解放して無効な状態を返す
		free(array.entries);
		array.entries = NULL;
	}
	free(fullstr);
	return (array);
}
