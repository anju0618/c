/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/31 13:45:27 by amakino           #+#    #+#             */
/*   Updated: 2026/04/04 17:58:51 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#ifdef TEST
# include <stdio.h>
#endif

int	ft_strlen(char *src)
{
	int	i;

	i = 0;
	while (src[i])
		i++;
	return (i);
}

char	*ft_strdup(char *src)
{
	char	*newstr;
	int		len;
	int		i;

	len = ft_strlen(src) + 1;
	newstr = (char *)malloc(sizeof(char) * len);
	if (newstr == NULL)
		return (NULL);
	i = 0;
	while (src[i])
	{
		newstr[i] = src[i];
		i++;
	}
	newstr[i] = '\0';
	return (newstr);
}

#ifdef TEST

int	main(void)
{
	char	*str;
	char	*dup;

	*str = "Hello Hell";
	dup = ft_strdup(str);
	printf("%s\n", dup);
	free(dup);
	return (0);
}
#endif
