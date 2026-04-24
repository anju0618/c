/* ************************************************************************** */
/* */
/* :::      ::::::::   */
/* ft_split.c                                         :+:      :+:    :+:   */
/* +:+ +:+         +:+     */
/* By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/* +#+#+#+#+#+   +#+           */
/* Created: 2026/04/07 12:09:44 by amakino           #+#    #+#             */
/* Updated: 2026/04/07 16:40:48 by amakino          ###   ########.fr       */
/* */
/* ************************************************************************** */

#include "ft_header.h"

/* * 指定されたサイズの文字列を新しくメモリ確保してコピーし、返す関数 
 */
char	*ft_add_word(char *src, int size)
{
	int		i;
	char	*dest;

	i = 0;
	dest = malloc (sizeof(char) * (size + 1));
	if (!dest)
		return (NULL);
	while (src[i] && i < size)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

/* 特定の文字が指定された文字セット(charset)に含まれているか判定する関数 */
int	ft_is_charset(char c, char *charset)
{
	int	i;

	i = 0;
	while (charset[i])
	{
		if (charset[i] == c)
			return (1);
		i++;
	}
	return (0);
}

/* * 連続する「印字可能文字（表示できる文字）」の長さをカウントする関数 
 * ここでは、印字不可能文字（改行など）を区切りとして単語の長さを測ります。
 */
int	ft_count_word_len(char *str)
{
	int	i;

	i = 0;
	while (str[i] && ft_is_printable(str[i]))
		i++;
	return (i);
}

/* * 文字列の中に、いくつの単語（印字可能文字の塊）が含まれているかを数える関数
 */
int	ft_count_word(char *str)
{
	int	i;
	int	count;
	int	word_len;

	i = 0;
	count = 0;
	word_len = 0;
	while (str[i])
	{
		/* 区切り文字（印字不可能文字）をスキップ */
		while (str[i] && !ft_is_printable(str[i]))
			i++;
		/* 次の単語の長さを取得 */
		word_len = ft_count_word_len(str + i);
		if (word_len)
			count++;
		i += word_len;
		word_len = 0;
	}
	return (count);
}

/* * 与えられた文字列を、非表示文字（改行など）を区切りとして分割し、
 * 文字列の配列（2次元配列）として返す関数（マップの行ごとの分割に利用）
 */
char	**ft_split(char *str)
{
	int		i;
	int		j;
	int		word_len;
	int		count_word;
	char	**tab;

	i = 0;
	j = 0;
	word_len = 0;
	/* 単語数を数えて、必要な配列のサイズを確保 */
	count_word = ft_count_word(str);
	tab = malloc(sizeof(char *) * (count_word + 1));
	if (!tab)
		return (NULL);
	while (str[i])
	{
		/* 区切り文字をスキップ */
		while (str[i] && !ft_is_printable(str[i]))
			i++;
		/* 単語の長さを取得し、新しい文字列として配列に格納 */
		word_len = ft_count_word_len(str + i);
		if (word_len)
			tab[j++] = ft_add_word(str + i, word_len);
		i += word_len;
		word_len = 0;
	}
	tab[j] = 0; /* 番兵（終端のNULLポインタ）をセット */
	return (tab);
}
