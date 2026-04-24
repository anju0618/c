/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* ft_get_map.c                                       :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2026/04/07 12:03:52 by amakino           #+#    #+#             */
/* Updated: 2026/04/07 16:38:55 by amakino          ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "ft_header.h"

/* * マップファイルの1行目から、行数指定以外の3つのパラメータ文字を取得する関数
 * (空き文字、障害物文字、塗りつぶし文字)
 * 文字列の末尾から順に抽出しています。
 */
void	ft_get_parameters(char *empty, char *obs, char *full, char *first_line)
{
	int	i;

	i = 0;
	/* 文字列の末尾（印字可能文字の最後）を探す */
	while (ft_is_printable(first_line[i]))
		i++;
	i--;
	
	/* 末尾から1つずつ、full, obs, emptyの順に文字を取得 */
	if (ft_is_printable(first_line[i]))
	{
		*full = first_line[i];
		i--;
	}
	if (ft_is_printable(first_line[i]))
	{
		*obs = first_line[i];
		i--;
	}
	if (ft_is_printable(first_line[i]))
	{
		*empty = first_line[i];
		i--;
	}
	/* もし文字を取得したさらに前の文字が数字でなければ（行数の指定でなければ）、不正とみなす */
	if (!ft_is_number(first_line[i]))
		*full = 0;
}

/* * ファイルや標準入力からマップ情報を読み込み、構造体に格納して返す関数
 */
t_map	ft_get_map(int argc, char *argv)
{
	t_map	map;
	char	**array_map;
	char	**only_map;

	/* 引数がない場合は標準入力から、ある場合はファイルから読み込む */
	if (!argc)
		array_map = ft_read_stdin();
	else
		array_map = ft_read_file(argv);
		
	/* 読み込みに失敗した場合はエラーフラグ(-1)をセット */
	if (!array_map)
	{
		map.is_valid = -1;
		return (map);
	}
	
	/* 1行目からマップの構成文字（パラメータ）を抽出 */
	ft_get_parameters(&map.empty, &map.obs, &map.full, array_map[0]);
	
	/* マップがルール通りに記述されているかバリデーションを実行 */
	map.is_valid = ft_is_map_valid(array_map, map);
	
	/* 1行目（パラメータ行）をスキップして、マップ本体のみをディープコピーする */
	only_map = ft_copy(array_map + 1);
	map.matrix = only_map;
	
	/* パラメータ文字が欠けている場合は無効 */
	if (!map.empty || !map.obs || !map.full)
		map.is_valid = 0;
	/* 各文字（空、障害、塗りつぶし）に同じ文字が指定されている場合は無効 */
	if (map.empty == map.obs || map.empty == map.full || map.full == map.obs)
		map.is_valid = 0;
		
	/* 元の配列は不要になったので解放 */
	ft_free(array_map);
	return (map);
}
