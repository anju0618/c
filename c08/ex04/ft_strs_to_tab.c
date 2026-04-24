/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strs_to_tab.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/05 13:49:52 by amakino           #+#    #+#             */
/*   Updated: 2026/04/07 13:18:55 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "ft_stock_str.h"

#ifdef TEST
# include <stdio.h>
#endif

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strdup(char *src)
{
	int		i;
	char	*dest;

	i = 0;
	while (src[i])
		i++;
	dest = (char *)malloc(sizeof(char) * (i + 1));
	if (!dest)
		return (NULL);
	i = 0;
	while (src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

struct s_stock_str	*ft_strs_to_tab(int ac, char **av)
{
	int					i;
	struct s_stock_str	*res;

	res = (struct s_stock_str *)malloc(sizeof(struct s_stock_str) * (ac + 1));
	if (!res)
		return (NULL);
	i = 0;
	while (i < ac)
	{
		res[i].size = ft_strlen(av[i]);
		res[i].str = av[i];
		res[i].copy = ft_strdup(av[i]);
		if (!res[i].copy)
			return (NULL);
		i++;
	}
	res[i].str = 0;
	return (res);
}

#ifdef TEST

int	main(int argc, char **argv)
{
	int					i;
	struct s_stock_str	*table;

	table = ft_strs_to_tab(argc, argv);
	if (!table)
		return (1);
	i = 0;
	while (table[i].str != 0)
	{
		printf("Index: %d\n", i);
		printf("  size: %d\n", table[i].size);
		printf("  str : %s\n", table[i].str);
		printf("  copy: %s\n", table[i].copy);
		free(table[i].copy);
		i++;
	}
	free(table);
	return (0);
}
#endif
