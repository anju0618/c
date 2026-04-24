#include "ft_header.h"

/* * 標準出力に文字列を出力し、最後に改行を追加する関数 
 */
void	ft_putstr(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		ft_putchar(str[i]);
		i++;
	}
	ft_putchar('\n');
}
