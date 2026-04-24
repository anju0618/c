/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   header.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mshimaku <mshimaku@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 17:02:05 by mshimaku          #+#    #+#             */
/*   Updated: 2026/04/05 16:38:01 by mshimaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEADER_H
# define HEADER_H

# include <stdlib.h>

typedef struct s_dict
{
	char		*key;
	char		*value;
	int			key_len;
}				t_dict;

typedef struct s_dict_array
{
	t_dict		*entries;
	int			size;
}				t_dict_array;

// string.c
int				ft_strlen(const char *str);
void			*ft_memset(void *b, int c, int len);
char			*ft_strcpy(char *dest, const char *src);
int				ft_strcmp(const char *s1, const char *s2);
char			*ft_strndup(char *src, int n);

// getdict.c
int				count_totalsize(int dict);
int				count_row(char *str);
char			*make_fullstr(char *dict_path, int num);
t_dict_array	make_struct(char *dict_path);

// set_dict.c
char			*get_key_str(char *str, int *i);
char			*get_val_str(char *str, int *i);
int				check_mandatory(t_dict *tab, int size);
int				fill_tab_content(t_dict *tab, char *str, int rows);

// sort_dict.c
void			sort_dict(t_dict_array array);
void			swap_dict(t_dict *a, t_dict *b);

// utils.c
int				is_gte(const char *a, const char *b);
void			strip_leading_zeros(char *str);

// logic.c
void			convert_nb(char *nb, t_dict_array array, int *first);
void			print_val(char *str, int *is_first);

// char_add.c　char_mul.c　char_div.c
char			*add(const char *a, const char *b);
char			*sub(const char *a, const char *b);
char			*mul(const char *a, const char *b);
char			*divmod(const char *a, const char *b, char **remainder_out);
#endif
