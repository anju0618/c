/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_dict.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 20:00:17 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/04 21:37:01 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

void	swap_dict(t_dict *a, t_dict *b)
{
	t_dict	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static int	needs_swap(t_dict a, t_dict b)
{
	if (a.key_len < b.key_len)
		return (1);
	if (a.key_len == b.key_len && ft_strcmp(a.key, b.key) < 0)
		return (1);
	return (0);
}

void	sort_dict(t_dict_array array)
{
	int	i;
	int	j;

	i = 0;
	while (i < array.size - 1)
	{
		j = 0;
		while (j < array.size - 1 - i)
		{
			if (needs_swap(array.entries[j], array.entries[j + 1]))
			{
				swap_dict(&array.entries[j], &array.entries[j + 1]);
			}
			j++;
		}
		i++;
	}
}
