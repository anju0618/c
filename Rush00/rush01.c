/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rush01.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 20:50:16 by amakino           #+#    #+#             */
/*   Updated: 2026/03/21 20:50:47 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

void	ft_putchar(char c);
void	print_char(int i, int j, int x, int y);

void	rush(int x, int y)
{
	int	i;
	int	j;

	if (x <= 0 || y <= 0)
		return ;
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
}
