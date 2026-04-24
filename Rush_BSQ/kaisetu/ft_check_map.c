/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* ft_check_map.c                                     :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2026/04/07 12:00:46 by amakino           #+#    #+#             */
/* Updated: 2026/04/07 16:37:39 by amakino          ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "ft_header.h"

/* * マップのすべての行が同じ長さ（文字数）であるかをチェックする関数
 */
int	ft_check_map_line_len(char **array_map)
{
	int	i;
	int	j;
	int	line_len;
	int	diff_len;

	i = 0;
	j = 0;
	line_len = 0;
	diff_len = 0;
	array_map++; /* 1行目(パラメータ行)をスキップ */
	
	while (array_map[i])
	{
		j = ft_strprintable_len(array_map[i]);
		/* 前の行と長さが異なる場合、差異カウントを増やす */
		if (line_len != j)
			diff_len++;
		line_len = j;
		j = 0;
		i++;
	}
	/* 初回以外に長さの違いが検出された場合（行の長さが不揃い）はエラー */
	if (diff_len > 1)
		return (0);
	return (1);
}

/* * マップの中身が指定された「空き文字」「障害物文字」のみで構成されているか、
 * および指定された行数と実際の行数が一致しているかをチェックする関数
 */
int	ft_check_map_line_value(char **array_map, t_map map)
{
	int	i;
	int	j;
	int	line_count;

	i = 0;
	j = 0;
	/* 1行目から、予定されている行数を取得する */
	line_count = ft_atoi(array_map[0]);
	array_map++; /* 1行目(パラメータ行)をスキップ */
	
	while (array_map[i])
	{
		while (ft_is_printable(array_map[i][j]))
		{
			/* 定義された空き文字・障害物文字以外が含まれている場合はエラー */
			if ((array_map[i][j] != map.empty && array_map[i][j] != map.obs))
				return (0);
			j++;
		}
		j = 0;
		i++;
	}
	/* 宣言された行数と実際の行数が合わない場合はエラー */
	if (line_count != i)
		return (0);
	return (1);
}

/* * マップがルールに沿っているか（有効か）を総合的に判定する関数
 */
int	ft_is_map_valid(char **array_map, t_map map)
{
	/* 長さチェック、中身・行数チェックのどちらかに引っかかれば無効(0) */
	if (!ft_check_map_line_len(array_map)
		|| !ft_check_map_line_value(array_map, map))
		return (0);
	return (1);
}
