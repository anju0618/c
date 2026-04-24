/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rush00.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 16:26:35 by amakino           #+#    #+#             */
/*   Updated: 2026/03/21 17:54:22 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

void	ft_putchar(char c);

void	print_char(int i, int j, int x, int y)
{
	if ((i == 1 || i == x) && (j == 1 || j == y))
		ft_putchar('o');
	else if (j == 1 || j == y)
		ft_putchar('-');
	else if (i == 1 || i == x)
		ft_putchar('|');
	else
		ft_putchar(' ');
}

void	rush(int x, int y)
{
	int	i;
	int	j;

	if (x == 0 || y == 0)
		return ;
	if (x < 0)
		x = -x;
	if (y < 0)
		y = -y;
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
