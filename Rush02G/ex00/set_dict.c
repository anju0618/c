/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_dict.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 17:31:09 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/05 17:09:26 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

char	*get_key_str(char *str, int *i)
{
	int	start;

	while (str[*i] == '\n')
		(*i)++;
	start = *i;
	while (str[*i] >= '0' && str[*i] <= '9')
		(*i)++;
	return (ft_strndup(&str[start], *i - start));
}

char	*get_val_str(char *str, int *i)
{
	int	start;

	while (str[*i] == ' ' || str[*i] == ':')
		(*i)++;
	start = *i;
	while (str[*i] && str[*i] != '\n')
		(*i)++;
	return (ft_strndup(&str[start], *i - start));
}

static int	is_in_dict(t_dict *tab, int size, char *target)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (ft_strcmp(tab[i].key, target) == 0)
			return (1);
		i++;
	}
	return (0);
}

int	check_mandatory(t_dict *tab, int size)
{
	static char	*m[] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
		"10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20",
		"30", "40", "50", "60", "70", "80", "90", "100", "1000",
		"1000000", "1000000000", NULL};
	int			i;

	i = 0;
	while (m[i])
	{
		if (!is_in_dict(tab, size, m[i]))
			return (0);
		i++;
	}
	return (1);
}

int	fill_tab_content(t_dict *tab, char *str, int rows)
{
	int	i;
	int	j;
	int	k;

	i = 0;
	j = -1;
	while (++j < rows)
	{
		tab[j].key = get_key_str(str, &i);
		while (str[i] == ' ')
			i++;
		if (str[i++] != ':')
			return (0);
		k = -1;
		while (++k < j)
			if (ft_strcmp(tab[k].key, tab[j].key) == 0)
				return (0);
		tab[j].value = get_val_str(str, &i);
		tab[j].key_len = ft_strlen(tab[j].key);
	}
	tab[j].key = NULL;
	return (check_mandatory(tab, rows));
}
