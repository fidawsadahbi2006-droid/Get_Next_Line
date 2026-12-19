/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fdahbi <fdahbi@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 08:31:20 by fdahbi            #+#    #+#             */
/*   Updated: 2026/12/15 20:32:26 by fdahbi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <unistd.h>

char		*get_next_line(int fd);
void		*ft_free(char *str, char *left);
char		*ft_strjoin(char *s1, char *s2);
size_t		ft_strlen(char *str);
char		*ft_strchr(char *s, int c);

#endif
