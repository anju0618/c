#include "header.h"

/*
** 文字列の長さを返す関数。NULL終端までの文字数をカウント。
*/
int	ft_strlen(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

/*
** srcからdestへ文字列をコピーする関数。終端の '\0' も付与する。
*/
char	*ft_strcpy(char *dest, const char *src)
{
	int	i;

	i = 0;
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

/*
** メモリ領域を指定された値(c)で指定された長さ(len)だけ埋める関数。
*/
void	*ft_memset(void *b, int c, int len)
{
	unsigned char	*ptr;
	int				i;

	ptr = (unsigned char *)b;
	i = 0;
	while (i < len)
	{
		ptr[i] = (unsigned char)c;
		i++;
	}
	return (b);
}

/*
** 2つの文字列を比較する関数。
** 一致していれば0、異なっていればその差(アスキーコードの差)を返す。
*/
int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 != '\0' && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

/*
** srcの文字列を最大n文字分だけ新しくmallocで確保した領域にコピー（複製）する関数。
*/
char	*ft_strndup(char *src, int n)
{
	int		i;
	char	*dest;

	dest = (char *)malloc(sizeof(char) * (n + 1));
	if (!dest)
		return (NULL);
	i = 0;
	while (i < n)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}
