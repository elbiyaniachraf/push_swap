/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisabri <aisabri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 10:19:04 by aisabri           #+#    #+#             */
/*   Updated: 2026/12/14 09:20:20 by aisabri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

void	ft_putstr_fd(const char *str, int fd)
{
	size_t	len;

	if (!str)
		return ;
	len = ft_strlen(str);
	write(fd, str, len);
}

void	ft_putnbr_fd(int n, int fd)
{
	long	m;
	char	c;

	m = n;
	if (m < 0)
	{
		write(fd, "-", 1);
		m = -m;
	}
	if (m > 9)
		ft_putnbr_fd(m / 10, fd);
	c = (m % 10) + '0';
	write(fd, &c, 1);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	int	i;

	if (s1 == s2 || !s1 || !s2)
		return (0);
	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}
