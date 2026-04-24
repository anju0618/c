/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_combn.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/22 19:17:11 by amakino           #+#    #+#             */
/*   Updated: 2026/03/22 19:20:57 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_display(int n, int *tab)
{
	int	i;
	int	is_last;

	i = 0;
	is_last = 1;
	while (i < n)
	{
		ft_putchar(tab[i] + '0');
		if (tab[i] != 10 - n + i)
			is_last = 0;
		i++;
	}
	if (is_last == 0)
	{
		write(1, ", ", 2);
	}
}

void	ft_solve(int n, int index, int start, int *tab)
{
	int	i;

	if (index == n)
	{
		ft_display(n, tab);
		return ;
	}
	i = start;
	while (i <= 9)
	{
		tab[index] = i;
		ft_solve(n, index + 1, i + 1, tab);
		i++;
	}
}

void	ft_print_combn(int n)
{
	int	tab[10];

	if (n <= 0 || n >= 10)
		return ;
	ft_solve(n, 0, 0, tab);
}
