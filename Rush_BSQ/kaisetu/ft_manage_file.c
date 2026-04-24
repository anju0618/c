/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* ft_manage_file.c                                   :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2026/04/07 12:05:15 by amakino           #+#    #+#             */
/* Updated: 2026/04/07 16:39:43 by amakino          ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "ft_header.h"

/* * 対象のファイルを一度読み込み、全体のサイズ（文字数）をカウントする関数。
 * 動的にメモリを確保するための準備として使用します。
 */
int	ft_get_file_size(char *dictpath, int *file)
{
	char	c;
	int		count;
	int		new_line;
	int		nbr_line;

	*file = open(dictpath, O_RDONLY);
	if (*file == -1)
		return (-1);
	count = 0;
	new_line = 0;
	nbr_line = 0;
	/* 1文字ずつ読み込み、連続する改行が2回以上来るかEOFまでループ */
	while (read(*file, &c, 1) && new_line < 2)
	{
		if (c == '\n')
		{
			nbr_line++;
			new_line++;
		}
		/* 文字が印字可能であれば、連続改行カウントをリセット */
		if (ft_is_printable(c))
			new_line = 0;
		count++;
	}
	/* 中身が空(行数が0)の場合や、異常な改行がある場合はエラー */
	if (nbr_line < 1 || new_line >= 2)
		return (0);
	return (count);
}

/* * 標準入力から巨大なバッファを用いてデータを読み込み、
 * 改行等の区切り文字で分割した文字列の配列(2次元配列)として返す関数
 */
char	**ft_read_stdin(void)
{
	char	*buffer;
	char	**split;
	int		bytes_read;

	buffer = malloc (sizeof(char) * (BUFFER_STDIN + 1));
	if (!buffer)
		return (0);
	bytes_read = read(0, buffer, BUFFER_STDIN);
	if (bytes_read <= 0)
	{
		free(buffer);
		return (0);
	}
	buffer[bytes_read] = '\0';
	split = ft_split(buffer); /* 文字列を分割処理にかける */
	free(buffer);
	return (split);
}

/* * 指定されたパスのファイルを読み込み、文字列の配列(2次元配列)として返す関数
 */
char	**ft_read_file(char *pathmap)
{
	char	*buffer;
	char	**split;
	int		file;
	int		size;
	int		bytes_read;

	/* 先にファイルサイズを計測 */
	size = ft_get_file_size(pathmap, &file);
	if (size <= 0)
		return (0);
	close(file);
	
	/* 計測したサイズに基づいて読み込み直す */
	file = open(pathmap, O_RDONLY);
	if (file == -1)
		return (0);
	buffer = malloc (sizeof(char) * (size + 1));
	if (!buffer)
	{
		close (file);
		return (0);
	}
	bytes_read = read(file, buffer, size);
	buffer[bytes_read] = '\0';
	
	/* 読み込んだ全データを分割処理にかける */
	split = ft_split(buffer);
	free(buffer);
	close(file);
	return (split);
}
