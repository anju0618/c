/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 18:17:40 by amakino           #+#    #+#             */
/*   Updated: 2026/03/29 13:02:01 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	check_row_right(int grid[9][9], int pos, int *clues, int size);
int	check_col_bottom(int grid[9][9], int pos, int *clues, int size);
int	check_early_top(int grid[9][9], int pos, int *clues, int size);
int	check_early_left(int grid[9][9], int pos, int *clues, int size);

int	is_duplicate(int grid[9][9], int pos, int num, int size)
{
	int	index;
	int	row;
	int	col;

	row = pos / size;
	col = pos % size;
	index = -1;
	while (++index < size)
	{
		if (grid[row][index] == num)
			return (1);
		if (grid[index][col] == num)
			return (1);
	}
	return (0);
}

int	is_valid_placement(int grid[9][9], int pos, int *clues, int size)
{
	if (!check_early_left(grid, pos, clues, size))
		return (0);
	if (!check_early_top(grid, pos, clues, size))
		return (0);
	if (pos % size == size - 1
		&& !check_row_right(grid, pos, clues, size))
		return (0);
	if (pos / size == size - 1
		&& !check_col_bottom(grid, pos, clues, size))
		return (0);
	return (1);
}

int	solve(int grid[9][9], int pos, int *clues, int size)
{
	int	num;
	int	row;
	int	col;

	if (pos == size * size)
		return (1);
	row = pos / size;
	col = pos % size;
	num = 0;
	while (++num <= size)
	{
		if (!is_duplicate(grid, pos, num, size))
		{
			grid[row][col] = num;
			if (is_valid_placement(grid, pos, clues, size))
			{
				if (solve(grid, pos + 1, clues, size))
					return (1);
			}
		}
	}
	grid[row][col] = 0;
	return (0);
}
