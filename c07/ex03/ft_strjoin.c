/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 18:53:35 by amakino           #+#    #+#             */
/*   Updated: 2026/04/05 11:49:43 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifdef TEST
# include <unistd.h>
#endif

#include <stdlib.h>

int	ft_strlen(char *str)
{
	int	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	get_total_len(int size, char **strs, char *sep)
{
	int	i;
	int	len;
	int	s_len;

	i = 0;
	len = 0;
	s_len = ft_strlen(sep);
	while (i < size)
		len += ft_strlen(strs[i++]);
	if (size > 0)
		len += s_len * (size - 1);
	return (len + 1);}

char	*ft_strcpy_move(char *dest, char *src)
{
	while (*src)
		*dest++ = *src++;
	return (dest);
}

char	*ft_strjoin(int size, char **strs, char *sep)
{
	char	*res;
	char	*curr;
	int		i;

	if (size <= 0)
	{
		res = malloc(1);
		if (res)
			res[0] = '\0';
		return (res);
	}
	res = malloc(sizeof(char) * get_total_len(size, strs, sep));
	if (!res)
		return (NULL);
	curr = res;
	i = 0;
	while (i < size)
	{
		curr = ft_strcpy_move(curr, strs[i]);
		if (i < size - 1)
			curr = ft_strcpy_move(curr, sep);
		i++;
	}
	*curr = '\0';
	return (res);
}
