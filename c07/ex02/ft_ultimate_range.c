/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ultimate_range.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 17:58:02 by amakino           #+#    #+#             */
/*   Updated: 2026/03/31 18:51:30 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#ifdef TEST
# include <stdio.h>
#endif

int	ft_ultimate_range(int **range, int min, int max)
{
	int	len;
	int	i;
	int	*res;

	if (max <= min)
	{
		*range = NULL;
		return (0);
	}
	len = max - min;
	res = (int *)malloc(sizeof(int) * len);
	if (res == NULL)
	{
		*range = NULL;
		return (-1);
	}
	i = 0;
	while (min < max)
		res[i++] = min++;
	*range = res;
	return (len);
}
#ifdef TEST

int	main(void)
{
	int	*ptr;
	int	size;
	int	i;

	size = ft_ultimate_range(&ptr, 5, 10);
	printf("Size: %d\n", size);
	i = 0;
	while (i < size)
		printf("%d, ", ptr[i++]);
	printf("\n");
	free(ptr);
	return (0);
}
#endif
