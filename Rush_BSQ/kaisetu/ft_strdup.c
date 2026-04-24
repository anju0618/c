#include "ft_header.h"

/* * 文字列を別のバッファ(dest)にコピーする関数 
 */
char	*ft_strcpy(char *dest, char *src)
{
	int	i;

	i = 0;
	while (src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

/* * 文字列の長さ分のメモリを動的に確保し、文字列の複製を作成して返す関数 
 */
char	*ft_strdup(char *src)
{
	char	*dest;

	/* 文字列長 + NULL文字('\0')分のメモリを確保 */
	dest = malloc(sizeof(char) * (ft_strlen(src) + 1));
	if (!dest)
		return (0);
	ft_strcpy(dest, src);
	return (dest);
}
