/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 14:38:40 by amakino           #+#    #+#             */
/*   Updated: 2026/03/29 12:23:17 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	put_error(void);
int		parse(char *str, int *clues);
int		solve(int grid[9][9], int pos, int *clues, int size);
void	print_grid(int grid[9][9], int size);

void	init_grid(int grid[9][9], int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			grid[i][j] = 0;
			j++;
		}
		i++;
	}
}

int	main(int argc, char **argv)
{
	int	grid[9][9];
	int	clues[36];
	int	size;

	if (argc != 2)
	{
		put_error();
		return (1);
	}
	size = parse(argv[1], clues);
	if (size == 0)
	{
		put_error();
		return (1);
	}
	init_grid(grid, size);
	if (solve(grid, 0, clues, size))
		print_grid(grid, size);
	else
	{
		put_error();
		return (1);
	}
	return (0);
}
