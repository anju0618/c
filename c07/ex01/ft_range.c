/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_range.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 17:36:04 by amakino           #+#    #+#             */
/*   Updated: 2026/04/01 20:37:33 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#ifdef TEST
# include <stdio.h>
#endif

int	*ft_range(int min, int max)
{
	int	*range;
	int	len;
	int	i;

	if (max <= min)
		return (NULL);
	len = max - min;
	range = (int *)malloc(sizeof(int) * len);
	if (range == NULL)
		return (NULL);
	i = 0;
	while (min < max)
	{
		range[i] = min;
		min++;
		i++;
	}
	return (range);
}

#ifdef TEST

int	main(void)
{
	int	*res;
	int	i;
	int	min;
	int	max;

	min = 5;
	max = 10;
	res = ft_range(min, max);
	if (!res)
		return (1);
	i = 0;
	while (i < (max - min))
	{
		printf("%d, ", res[i]);
		i++;
	}
	printf("\n");
	free(res);
	return (0);
}
#endif
