/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_div.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 21:06:51 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/04 21:39:24 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

static char	div_get_digit(char *current, const char *b)
{
	char	digit;
	char	*temp;

	digit = 0;
	while (is_gte(current, b))
	{
		temp = sub(current, b);
		if (!temp)
			break ;
		ft_strcpy(current, temp);
		free(temp);
		digit++;
	}
	return (digit);
}

static void	div_fill_quot(char *current, char *quot_temp,
				const char *a, const char *b)
{
	int	len_a;
	int	current_len;
	int	i;

	len_a = ft_strlen(a);
	i = 0;
	while (i < len_a)
	{
		current_len = ft_strlen(current);
		current[current_len] = a[i];
		current[current_len + 1] = '\0';
		strip_leading_zeros(current);
		quot_temp[i] = '0' + div_get_digit(current, b);
		i++;
	}
	quot_temp[len_a] = '\0';
}

static char	*div_make_quot(char *quot_temp, int length)
{
	char	*quotient;

	quotient = malloc(length + 1);
	if (!quotient)
		return (NULL);
	ft_strcpy(quotient, quot_temp);
	strip_leading_zeros(quotient);
	return (quotient);
}

static char	*make_remainder(const char *current)
{
	char	*remainder;
	int		length;

	if (*current == '\0')
	{
		remainder = malloc(2);
		if (!remainder)
			return (NULL);
		remainder[0] = '0';
		remainder[1] = '\0';
		return (remainder);
	}
	length = ft_strlen(current);
	remainder = malloc(length + 1);
	if (!remainder)
		return (NULL);
	ft_strcpy(remainder, current);
	return (remainder);
}

char	*divmod(const char *a, const char *b, char **remainder_out)
{
	int		len_a;
	char	*current;
	char	*quot_temp;
	char	*quotient;

	len_a = ft_strlen(a);
	current = malloc(len_a + 2);
	if (current)
		ft_memset(current, 0, len_a + 2);
	quot_temp = malloc(len_a + 1);
	if (!current || !quot_temp)
	{
		free(current);
		free(quot_temp);
		return (NULL);
	}
	div_fill_quot(current, quot_temp, a, b);
	quotient = div_make_quot(quot_temp, len_a);
	free(quot_temp);
	if (remainder_out)
		*remainder_out = make_remainder(current);
	free(current);
	return (quotient);
}
