/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* ft_solver.c                                        :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2026/04/07 12:09:20 by amakino           #+#    #+#             */
/* Updated: 2026/04/07 16:40:36 by amakino          ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "ft_header.h"

/* * マップ内の最大の正方形を見つけるメインアルゴリズム
 * マップのすべての座標を探索の始点（左上）として試し、最大のものを記録します。
 */
t_map	ft_solver(t_map map)
{
	int			x;
	int			y;
	t_square	square;
	t_square	tmp;

	x = 0;
	square.x_end = -1; // 初期値としてサイズ0になるように設定
	square.x_start = 0;
	
	/* マップのすべての行(x)をループ */
	while (x < x_size(map.matrix))
	{
		y = 0;
		/* マップのすべての列(y)をループ */
		while (y < y_size(map.matrix))
		{
			/* (x, y)を始点として作成可能な最大の正方形を探す */
			tmp = find_square(map, square, x, y);
			/* より大きな正方形が見つかった場合、記録を更新する */
			if (tmp.x_start != -1 && square_size(tmp) > square_size(square))
				square = tmp;
			y++;
		}
		x++;
	}
	/* 見つけた最大の正方形をマップ上で塗りつぶす */
	map = fill_square(map, square);
	return (map);
}

/* * 指定された座標(x_start, y_start)を左上として、
 * 現在の最大サイズよりも大きな正方形が作れるか探索する関数
 */
t_square	find_square(t_map map, t_square square, int x_start, int y_start)
{
	t_square	newsquare;

	newsquare.x_start = x_start;
	newsquare.y_start = y_start;
	/* 既存の最大サイズ+1の大きさから探索を始めることで無駄を省く */
	newsquare.x_end = x_start + square_size(square);
	newsquare.y_end = y_start + square_size(square);
	
	/* そもそもそのサイズで正方形が作れない場合は早期リターン */
	if (!check_square(map, newsquare))
	{
		newsquare.x_start = -1;
		return (newsquare);
	}
	/* 作れる場合は、障害物にぶつかるかマップの端に到達するまでサイズを拡大し続ける */
	while (check_square(map, newsquare))
	{
		newsquare.x_end++;
		newsquare.y_end++;
	}
	/* 失敗したサイズの1つ前（成功した最大のサイズ）に戻す */
	newsquare.x_end--;
	newsquare.y_end--;
	return (newsquare);
}

/* * 正方形の1辺の長さ（サイズ）を計算する関数
 */
int	square_size(t_square square)
{
	return (square.x_end - square.x_start + 1);
}

/* * 指定された正方形の範囲内に障害物がないか、
 * またマップの範囲内に収まっているかをチェックする関数
 */
int	check_square(t_map map, t_square square)
{
	int	x;
	int	y;

	/* マップの枠組みからはみ出している場合はNG */
	if (square.x_end > x_size(map.matrix) - 1
		|| square.y_end > y_size(map.matrix) - 1)
		return (0);
		
	/* 正方形の範囲内をすべてスキャンし、障害物(obs)があればNG */
	x = square.x_start;
	while (x <= square.x_end)
	{
		y = square.y_start;
		while (y <= square.y_end)
		{
			if (map.matrix[x][y] == map.obs)
				return (0);
			y++;
		}
		x++;
	}
	return (1); /* 問題なし */
}

/* * 見つかった最大の正方形の範囲を、指定された塗りつぶし文字(full)で書き換える関数
 */
t_map	fill_square(t_map map, t_square square)
{
	int	x;
	int	y;

	if (map.matrix == NULL)
		return (map);
		
	x = square.x_start;
	while (x <= square.x_end)
	{
		y = square.y_start;
		while (y <= square.y_end)
		{
			/* 該当座標を塗りつぶし文字に変更 */
			map.matrix[x][y] = map.full;
			y++;
		}
		x++;
	}
	return (map);
}
