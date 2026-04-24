/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rev_params.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 14:28:02 by amakino           #+#    #+#             */
/*   Updated: 2026/03/30 14:36:41 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	main(int argc, char **argv)
{
	int	i;
	int	j;

	i = argc;
	while (--i > 0)
	{
		j = -1;
		while (argv[i][++j])
		{
			write(1, &argv[i][j], 1);
		}
		write(1, "\n", 1);
	}
	return (0);
}
