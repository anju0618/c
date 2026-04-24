/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rush01.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: senagaha <senagaha@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 20:50:16 by amakino           #+#    #+#             */
/*   Updated: 2026/03/22 15:48:11 by senagaha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	ft_putchar(char c);

void	print_error(int code)
{
	if (code == 1)
		write(2, "Value must be natural number !!", 32);
	else if (code == 2)
		write(2, "Value is too large !!", 21);
	return ;
}

int	check_numbers(int x, int y)
{
	if (x <= 0 || y <= 0)
	{
		print_error(1);
		return (1);
	}
	if (x > 1000000 / y)
	{
		print_error(2);
		return (1);
	}
	return (0);
}

void	print_char(int i, int j, int x, int y)
{
	if (j == 1 && i == 1)
		ft_putchar('/');
	else if ((j == 1 && i == x) || (j == y && i == 1))
		ft_putchar('\\');
	else if (j == y && i == x)
		ft_putchar('/');
	else if (i == 1 || i == x || j == 1 || j == y)
		ft_putchar('*');
	else
		ft_putchar(' ');
}

int	rush(int x, int y)
{
	int	i;
	int	j;

	if (check_numbers(x, y))
		return (1);
	j = 1;
	while (j <= y)
	{
		i = 1;
		while (i <= x)
		{
			print_char(i, j, x, y);
			i++;
		}
		ft_putchar('\n');
		j++;
	}
	return (0);
}
