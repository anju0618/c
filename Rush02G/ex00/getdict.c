/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getdict.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 16:01:50 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/05 17:13:53 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"
#include <fcntl.h>
#include <unistd.h>

// 全体サイズのメモリをmallocするためのcount(intでcountできない場合も理論上あるかも？)
int	count_totalsize(int dict)
{
	char	temp[1000];
	int		temp_size;
	int		total_size;

	total_size = 0;
	temp_size = read(dict, temp, 1000);
	while (temp_size > 0)
	{
		total_size += temp_size;
		temp_size = read(dict, temp, 1000);
	}
	if (temp_size == -1)
		return (-1);
	return (total_size);
}

// 実際に有効な行数を数える。
int	count_row(char *str)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == '\n')
		{
			i++;
			continue ;
		}
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		while (str[i] >= '0' && str[i] <= '9')
			i++;
		while (str[i] == ' ')
			i++;
		if (str[i++] != ':')
			return (-1);
		count++;
		while (str[i] && str[i] != '\n')
			i++;
	}
	return (count);
}

// dictと全部のサイズ投げたらすべて入れた文字列にして返す
char	*make_fullstr(char *dict_path, int num)
{
	char	*str;
	int		res;
	int		dict;

	dict = open(dict_path, O_RDONLY);
	if (dict == -1)
		return (NULL);
	str = (char *)malloc(sizeof(char) * (num + 1));
	if (str == NULL)
		return (NULL);
	res = read(dict, str, num);
	close(dict);
	if (res == -1)
	{
		free(str);
		return (NULL);
	}
	str[res] = '\0';
	return (str);
}

// ファイルを開いてサイズを取得し、閉じるまでの処理を分離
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

t_dict_array	make_struct(char *dict_path)
{
	int				wordscount;
	char			*fullstr;
	t_dict_array	array;

	array.entries = NULL;
	array.size = 0;
	wordscount = get_dict_size(dict_path);
	fullstr = make_fullstr(dict_path, wordscount);
	if (wordscount == -1 || !fullstr)
		return (array);
	array.size = count_row(fullstr);
	if (array.size != -1)
	{
		array.entries = (t_dict *)malloc(sizeof(t_dict) * (array.size + 1));
		if (array.entries && fill_tab_content(array.entries, fullstr,
				array.size))
		{
			free(fullstr);
			return (array);
		}
		free(array.entries);
		array.entries = NULL;
	}
	free(fullstr);
	return (array);
}
