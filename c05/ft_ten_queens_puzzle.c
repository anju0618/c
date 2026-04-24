/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ten_queens_puzzle.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 11:50:17 by amakino           #+#    #+#             */
/*   Updated: 2026/03/30 11:57:24 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

void	print_board(int *board, int size)
{
	int		i;
	char	c;

	i = -1;
	while (++i < size)
	{
		c = board[i] + '0';
		write(1, &c, 1);
	}
	write(1, "\n", 1);
}

int	is_safe(int *board, int pos, int row)
{
	int	index;

	index = -1;
	while (++index < pos)
	{
		if (board[index] == row)
			return (0);
		if ((board[index] - row) == (index - pos)
			|| (board[index] - row) == (pos - index))
			return (0);
	}
	return (1);
}

void	backtrack(int *board, int pos, int size, int *count)
{
	int	row;

	if (pos == size)
	{
		print_board(board, size);
		*count += 1;
		return ;
	}
	row = -1;
	while (++row < size)
	{
		if (is_safe(board, pos, row))
		{
			board[pos] = row;
			backtrack(board, pos + 1, size, count);
		}
	}
}

int	ft_ten_queens_puzzle(void)
{
	int	board[10];
	int	count;
	int	i;

	i = -1;
	while (++i < 10)
		board[i] = 0;
	count = 0;
	backtrack(board, 0, 10, &count);
	return (count);
}
