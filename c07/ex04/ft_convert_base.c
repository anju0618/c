/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert_base.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 15:22:25 by amakino           #+#    #+#             */
/*   Updated: 2026/04/04 18:03:48 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

int	check_base(char *base)
{
	int	i;
	int	j;

	i = 0;
	if (!base[0] || !base[1])
		return (0);
	while (base[i])
	{
		if (base[i] == '+' || base[i] == '-' || base[i] <= 32)
			return (0);
		j = i + 1;
		while (base[j])
		{
			if (base[i] == base[j])
				return (0);
			j++;
		}
		i++;
	}
	return (i);
}

int	get_nb(char c, char *base)
{
	int	i;

	i = 0;
	while (base[i])
	{
		if (base[i] == c)
			return (i);
		i++;
	}
	return (-1);
}

int	ft_atoi_base(char *str, char *base)
{
	int	i;
	int	sign;
	int	res;
	int	base_len;

	i = 0;
	res = 0;
	sign = 1;
	base_len = check_base(base);
	if (base_len < 2)
		return (0);
	while ((str[i] >= 9 && str[i] < 13) || str[i] == 32)
		i++;
	while (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	while (get_nb(str[i], base) != -1)
	{
		res = res * base_len + get_nb(str[i], base);
		i++;
	}
	return (res * sign);
}

int	get_len(int nbr, int base_len)
{
	long	n;
	int		len;
	int		b_to_len;
	char	*res;

}

char	*ft_convert_base(char *nbr, char *base_from, char *base_to)
{
}
