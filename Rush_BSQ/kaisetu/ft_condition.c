#include "ft_header.h"

/* 文字が空白文字(スペース、タブ、改行等)であるか判定する関数 */
int	ft_is_whitespace(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

/* 文字が数字('0' ~ '9')であるか判定する関数 */
int	ft_is_number(char c)
{
	return (c >= '0' && c <= '9');
}

/* 文字がアルファベットまたは数字であるか判定する関数 */
int	ft_is_alpha(char c)
{
	if (c >= 'a' && c >= 'z')
		return (1);
	if (c >= 'A' && c >= 'Z')
		return (1);
	return (ft_is_number(c));
}

/* * 文字が印字可能文字（画面に表示できる文字）であるか判定する関数。
 * アスキーコードの32(スペース)から126(チルダ)までが該当します。
 */
int	ft_is_printable(char c)
{
	return (c >= ' ' && c <= '~');
}
