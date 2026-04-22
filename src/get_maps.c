/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_maps.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 22:31:36 by yayiker           #+#    #+#             */
/*   Updated: 2025/04/06 22:31:37 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include "../libft/libft.h"
#include <stdlib.h>

/* Harita dosyasını satır satır okur ve t_game yapısındaki map matrisine aktarır */
void	get_maps(t_game *game, int fd)
{
	int		i;
	char	*c;
	int		y;

	i = 0;
	y = game->line + 1; // get_next_line'ın son NULL satırı için +1
	// Harita satırları için bellek ayır
	game->map = (char **)malloc(sizeof(char *) * y);
	if (!game->map)
		ft_exit("Error: Failed to allocate memory for map", game);
	while (i < y)
	{
		c = get_next_line(fd); // Dosyadan bir satır oku
		// Satır sonundaki yenisatır (\n) karakterini temizleyerek kaydet
		game->map[i] = ft_strtrim(c, "\n");
		i++;
		free(c);
	}
}
