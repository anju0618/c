/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logic.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 21:09:21 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/04 22:00:25 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"
#include <unistd.h>

void	print_val(char *str, int *is_first)
{
	if (!(*is_first))
		write(1, " ", 1);
	while (*str)
	{
		write(1, str, 1);
		str++;
	}
	*is_first = 0;
}

static void	handle_division(char *nb, t_dict entry, t_dict_array array,
		int *first)
{
	char	*q;
	char	*r;

	q = divmod(nb, entry.key, &r);
	if (is_gte(entry.key, "100"))
		convert_nb(q, array, first);
	print_val(entry.value, first);
	if (ft_strcmp(r, "0") != 0)
		convert_nb(r, array, first);
	free(q);
	free(r);
}

void	convert_nb(char *nb, t_dict_array array, int *first)
{
	int	i;

	i = 0;
	while (i < array.size)
	{
		if (is_gte(nb, array.entries[i].key))
		{
			if (ft_strcmp(nb, array.entries[i].key) == 0
				&& !is_gte(array.entries[i].key, "100"))
			{
				print_val(array.entries[i].value, first);
				return ;
			}
			handle_division(nb, array.entries[i], array, first);
			return ;
		}
		i++;
	}
}
