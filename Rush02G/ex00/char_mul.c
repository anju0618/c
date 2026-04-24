/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char_mul.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 21:06:56 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/04 21:07:06 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "header.h"

static int	mul_prod_loop(char *buffer, const char *a, int base_pos,
		char digit_b)
{
	int	len_a;
	int	carry;
	int	j;

	len_a = ft_strlen(a);
	carry = 0;
	j = 0;
	while (j < len_a)
	{
		carry += (a[len_a - 1 - j] - '0') * digit_b + (buffer[base_pos - j]
				- '0');
		buffer[base_pos - j] = (carry % 10) + '0';
		carry = carry / 10;
		j++;
	}
	return (carry);
}

static void	mul_carry_loop(char *buffer, int pos, int carry)
{
	int	sum;

	while (carry > 0 && pos >= 0)
	{
		sum = buffer[pos] - '0' + carry;
		carry = sum / 10;
		buffer[pos] = (sum % 10) + '0';
		pos--;
	}
}

char	*mul(const char *a, const char *b)
{
	int		len_a;
	int		len_b;
	char	*buffer;
	char	digit_b;
	int		i;

	len_a = ft_strlen(a);
	len_b = ft_strlen(b);
	buffer = malloc(len_a + len_b + 1);
	if (!buffer)
		return (NULL);
	ft_memset(buffer, '0', len_a + len_b);
	buffer[len_a + len_b] = '\0';
	i = 0;
	while (i < len_b)
	{
		digit_b = b[len_b - 1 - i] - '0';
		mul_carry_loop(buffer, (len_a + len_b - 1) - i - len_a,
			mul_prod_loop(buffer, a, (len_a + len_b - 1) - i, digit_b));
		i++;
	}
	strip_leading_zeros(buffer);
	return (buffer);
}
