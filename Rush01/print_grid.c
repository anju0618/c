/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_grid.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 18:20:02 by amakino           #+#    #+#             */
/*   Updated: 2026/03/29 14:08:10 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	print_grid(int grid[9][9], int size)
{
	int		y;
	int		x;
	char	c;

	y = 0;
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			c = grid[y][x] + '0';
			write(1, &c, 1);
			if (x < size - 1)
				write(1, " ", 1);
			x++;
		}
		write(1, "\n", 1);
		y++;
	}
}
