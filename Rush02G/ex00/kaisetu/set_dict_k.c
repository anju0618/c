#include "header.h"

/*
** 文字列からキー（数値の文字列部分）を抽出し、複製して返す関数。
*/
char	*get_key_str(char *str, int *i)
{
	int	start;

	// 先頭の改行をスキップ
	while (str[*i] == '\n')
		(*i)++;
	start = *i;
	
	// 数字が続く限りインデックスを進める
	while (str[*i] >= '0' && str[*i] <= '9')
		(*i)++;
	
	// 抽出した部分文字列を複製(strndup)して返す
	return (ft_strndup(&str[start], *i - start));
}

/*
** 文字列から値（単語部分）を抽出し、複製して返す関数。
*/
char	*get_val_str(char *str, int *i)
{
	int	start;

	// キーの後のスペースとコロンをスキップ
	while (str[*i] == ' ' || str[*i] == ':')
		(*i)++;
	
	// さらに値の先頭にあるかもしれないスペースを考慮しつつ、改行までを進める
	start = *i;
	while (str[*i] && str[*i] != '\n')
		(*i)++;
	
	return (ft_strndup(&str[start], *i - start));
}

/*
** 特定のキー(target)が辞書配列の中に存在するかどうかを確認する補助関数。
*/
static int	is_in_dict(t_dict *tab, int size, char *target)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (ft_strcmp(tab[i].key, target) == 0)
			return (1); // 見つかった
		i++;
	}
	return (0); // 見つからなかった
}

/*
** subjectで指定されている、Rush-02を解く上で最低限必要なキーが
** 全て辞書内に存在しているか(必須項目チェック)を行う関数。
*/
int	check_mandatory(t_dict *tab, int size)
{
	// 必須となるキーのリスト
	static char	*m[] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
		"10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20",
		"30", "40", "50", "60", "70", "80", "90", "100", "1000",
		"1000000", "1000000000", NULL};
	int			i;

	i = 0;
	while (m[i])
	{
		// 1つでも欠けていればエラー(0を返す)
		if (!is_in_dict(tab, size, m[i]))
			return (0);
		i++;
	}
	return (1); // 全て存在すればOK
}

/*
** 文字列(str)から一行ずつキーとバリューを読み取り、構造体配列(tab)を埋める関数。
** 同時にフォーマットエラーやキーの重複チェックも行う。
*/
int	fill_tab_content(t_dict *tab, char *str, int rows)
{
	int	i;
	int	j;
	int	k;

	i = 0;
	j = -1;
	while (++j < rows)
	{
		// キーを取得
		tab[j].key = get_key_str(str, &i);
		
		// フォーマットチェック：キーの後にスペースが続く可能性を考慮し、コロンがあるか確認
		while (str[i] == ' ')
			i++;
		if (str[i++] != ':')
			return (0);
			
		// 重複チェック：今追加しようとしているキーが既に前の行に存在しないか確認
		k = -1;
		while (++k < j)
			if (ft_strcmp(tab[k].key, tab[j].key) == 0)
				return (0); // 重複があればエラー
				
		// バリューを取得し、キーの長さも保存（後のソートのため）
		tab[j].value = get_val_str(str, &i);
		tab[j].key_len = ft_strlen(tab[j].key);
	}
	tab[j].key = NULL; // 終端の目印として設定
	
	// 必須項目が全て揃っているかチェックして結果を返す
	return (check_mandatory(tab, rows));
}
