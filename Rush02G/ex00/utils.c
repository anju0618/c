/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 19:58:46 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/05 16:30:36 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

int	is_gte(const char *a, const char *b)
{
	int	len_a;
	int	len_b;

	len_a = ft_strlen((char *)a);
	len_b = ft_strlen((char *)b);
	if (len_a > len_b)
		return (1);
	if (len_a < len_b)
		return (0);
	return (ft_strcmp((char *)a, (char *)b) >= 0);
}

void	strip_leading_zeros(char *str)
{
	int	i;
	int	j;

	i = 0;
	while (str[i] == '0' && str[i + 1] != '\0')
		i++;
	if (i == 0)
		return ;
	j = 0;
	while (str[i])
	{
		str[j] = str[i];
		i++;
		j++;
	}
	str[j] = '\0';
}
