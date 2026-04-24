/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_add.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 21:06:44 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/04 21:06:46 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

static void	add_fill_temp(const char *a, const char *b, char *temp, int max_len)
{
	int	len_a;
	int	len_b;
	int	carry;
	int	i;
	int	sum;

	len_a = ft_strlen(a);
	len_b = ft_strlen(b);
	carry = 0;
	i = 0;
	while (i <= max_len)
	{
		sum = carry;
		if (i < len_a)
			sum += a[len_a - 1 - i] - '0';
		if (i < len_b)
			sum += b[len_b - 1 - i] - '0';
		carry = (sum >= 10);
		temp[i] = (sum % 10) + '0';
		i++;
	}
	temp[i] = '\0';
}

static void	sub_fill_temp(const char *a, const char *b, char *temp)
{
	int	len_a;
	int	len_b;
	int	borrow;
	int	i;
	int	diff;

	len_a = ft_strlen(a);
	len_b = ft_strlen(b);
	borrow = 0;
	i = 0;
	while (i < len_a)
	{
		diff = a[len_a - 1 - i] - '0' - borrow;
		if (i < len_b)
			diff -= b[len_b - 1 - i] - '0';
		borrow = (diff < 0);
		if (diff < 0)
			diff += 10;
		temp[i] = diff + '0';
		i++;
	}
	temp[len_a] = '\0';
}

static void	reverse_into(const char *src, char *dst, int length)
{
	int	i;

	i = 0;
	while (i < length)
	{
		dst[i] = src[length - 1 - i];
		i++;
	}
	dst[length] = '\0';
}

char	*add(const char *a, const char *b)
{
	int		len_a;
	int		len_b;
	int		max_len;
	char	*temp;
	char	*result;

	len_a = ft_strlen(a);
	len_b = ft_strlen(b);
	max_len = len_a;
	if (len_b > len_a)
		max_len = len_b;
	temp = malloc(max_len + 2);
	result = malloc(max_len + 2);
	if (!temp || !result)
	{
		free(temp);
		free(result);
		return (NULL);
	}
	add_fill_temp(a, b, temp, max_len);
	reverse_into(temp, result, max_len + 1);
	free(temp);
	strip_leading_zeros(result);
	return (result);
}

char	*sub(const char *a, const char *b)
{
	int		len_a;
	char	*temp;
	char	*result;

	len_a = ft_strlen(a);
	temp = malloc(len_a + 1);
	result = malloc(len_a + 1);
	if (!temp || !result)
	{
		free(temp);
		free(result);
		return (NULL);
	}
	sub_fill_temp(a, b, temp);
	reverse_into(temp, result, len_a);
	free(temp);
	strip_leading_zeros(result);
	return (result);
}
