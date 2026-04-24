#include "ft_header.h"

/* * 標準出力(コンソール)に1文字出力する関数 
 */
void	ft_putchar(char c)
{
	write (1, &c, 1);
}
