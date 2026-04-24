/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 19:06:04 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/05 16:06:55 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"
#include <unistd.h>

// 入力が正の整数か
static int	is_invalid(char *str)
{
	int	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (1);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (1);
		i++;
	}
	return (0);
}

// 確保した全てのメモリを解放する
static void	free_all(t_dict_array array)
{
	int	i;

	i = 0;
	while (i < array.size)
	{
		free(array.entries[i].key);
		free(array.entries[i].value);
		i++;
	}
	free(array.entries);
}

// 主要部
static void	process_rush(char *nb, char *dict_path)
{
	t_dict_array	array;
	int				first;

	first = 1;
	array = make_struct(dict_path);
	if (!array.entries)
	{
		write(1, "Dict Error\n", 11);
		return ;
	}
	sort_dict(array);
	convert_nb(nb, array, &first);
	write(1, "\n", 1);
	free_all(array);
}

int	main(int argc, char **argv)
{
	char	*nb;
	char	*dict_path;

	nb = NULL;
	dict_path = "numbers.dict";
	if (argc == 2)
		nb = argv[1];
	else if (argc == 3)
	{
		dict_path = argv[1];
		nb = argv[2];
	}
	if (!nb || is_invalid(nb))
	{
		write(1, "Error\n", 6);
		return (1);
	}
	strip_leading_zeros(nb);
	process_rush(nb, dict_path);
	return (0);
}
