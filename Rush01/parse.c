/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amakino <amakino@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 18:16:50 by amakino           #+#    #+#             */
/*   Updated: 2026/03/29 14:08:00 by amakino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	parse(char *str, int *clues)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] >= '1' && str[i] <= '9')
		{
			if (count >= 36)
				return (0);
			clues[count++] = str[i] - '0';
		}
		else if (str[i] != ' ')
			return (0);
		i++;
	}
	if (count > 0 && count % 4 == 0)
		return (count / 4);
	return (0);
}
