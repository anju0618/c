/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 12:33:02 by amakino           #+#    #+#             */
/*   Updated: 2026/03/29 14:07:25 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	count_visible(int *line, int size)
{
	int	i;
	int	max;
	int	count;

	i = -1;
	max = 0;
	count = 0;
	while (++i < size)
	{
		if (line[i] > max)
		{
			max = line[i];
			count++;
		}
	}
	return (count);
}

int	check_row_right(int grid[9][9], int pos, int *clues, int size)
{
	int	x;
	int	temp[9];

	x = -1;
	while (++x < size)
		temp[x] = grid[pos / size][size - 1 - x];
	if (count_visible(temp, size) != clues[pos / size + size * 3])
		return (0);
	return (1);
}

int	check_col_bottom(int grid[9][9], int pos, int *clues, int size)
{
	int	y;
	int	temp[9];

	y = -1;
	while (++y < size)
		temp[y] = grid[size - 1 - y][pos % size];
	if (count_visible(temp, size) != clues[pos % size + size])
		return (0);
	return (1);
}

int	check_early_top(int grid[9][9], int pos, int *clues, int size)
{
	int	i;
	int	max;
	int	count;

	i = -1;
	max = 0;
	count = 0;
	while (++i <= pos / size)
	{
		if (grid[i][pos % size] > max)
		{
			max = grid[i][pos % size];
			count++;
		}
	}
	if (count > clues[pos % size]
		|| count + (size - 1 - pos / size) < clues[pos % size])
		return (0);
	return (1);
}

int	check_early_left(int grid[9][9], int pos, int *clues, int size)
{
	int	i;
	int	max;
	int	count;

	i = -1;
	max = 0;
	count = 0;
	while (++i <= pos % size)
	{
		if (grid[pos / size][i] > max)
		{
			max = grid[pos / size][i];
			count++;
		}
	}
	if (count > clues[pos / size + size * 2]
		|| count + (size - 1 - pos % size) < clues[pos / size + size * 2])
		return (0);
	return (1);
}
