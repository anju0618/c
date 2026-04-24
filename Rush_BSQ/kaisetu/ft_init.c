/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* ft_init.c                                          :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2026/04/07 12:04:32 by amakino           #+#    #+#             */
/* Updated: 2026/04/07 16:39:33 by amakino          ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "ft_header.h"

/* * 解答が書き込まれたマップ全体を標準出力に表示する関数 
 */
void	ft_print_solution(t_map map)
{
	int	i;

	i = 0;
	while (map.matrix[i])
	{
		ft_putstr(map.matrix[i]);
		i++;
	}
}

/* * 1つのマップに対する処理のメインフローを管理する関数
 * マップの読み込み、バリデーション、アルゴリズムの実行、結果出力、メモリ解放を行います。
 */
int	ft_init(int argc, char *argv)
{
	t_map	map;

	/* マップ情報をファイルまたは標準入力から取得 */
	map = ft_get_map(argc, argv);
	
	/* マップが不正（バリデーション失敗など）な場合の処理 */
	if (!map.is_valid)
	{
		ft_error_map();
		ft_free_map(map); // 確保されたメモリを解放
		return (0);
	}
	/* ファイルが読み込めないなどの致命的なエラーの場合 */
	else if (map.is_valid < 0)
	{
		ft_error_map();
		return (0);
	}
	
	/* アルゴリズムを実行して最大の正方形を見つけ、塗りつぶす */
	ft_solver(map);
	
	/* 結果を画面に出力する */
	ft_print_solution(map);
	
	/* 使用し終わったマップのメモリを解放する */
	ft_free_map(map);
	return (1);
}
