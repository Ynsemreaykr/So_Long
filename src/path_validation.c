/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 22:33:21 by yayiker           #+#    #+#             */
/*   Updated: 2025/04/08 22:35:07 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include <stdbool.h>
#include "../libft/libft.h"
#include <unistd.h>
#include <stdlib.h>

/* Flood fill algoritması için haritanın bir kopyasını oluşturur */
static void	map_malloc_path(t_game *game, int fd)
{
	int		i;
	char	*c;
	int		y;

	i = 0;
	y = game->line + 1;
	// Geçici harita için yer ayır
	game->map_floodfill = (char **)malloc(sizeof(char *) * y);
	if (!game->map_floodfill)
		free_img(game);
	while (i < y)
	{
		c = get_next_line(fd);
		game->map_floodfill[i] = ft_strtrim(c, "\n");
		i++;
		free(c);
	}
}

/* Rekürsif (Özyinelemeli) olarak haritayı tarar ve her yere ulaşılabiliyor mu bakar */
static int	fill(t_game *game, int line, int col)
{
	static int	exit = 0; // Çıkışa ulaşıldı mı?
	static int	cols = 0; // Kaç tane nesneye ulaşıldı?

	// Sınır dışı kontrolü
	if (line < 0 || col < 0 || line >= game->line || col >= game->col)
		return (0);
	// Ziyaret edilen yer, duvar veya hata kontrolü
	else if (game->map_floodfill[line][col] == 'X')
		return (0);
	else if (game->map_floodfill[line][col] == '1')
		return (0);
	// Çıkışa ulaşıldıysa işaretle
	else if (game->map_floodfill[line][col] == 'E')
		exit = 1;
	
	// Nesneye ulaşıldıysa sayaç artır
	if (game->map_floodfill[line][col] == 'C')
		cols++;
	
	// Ziyaret edilen yeri 'X' olarak işaretle (sonsuz döngüyü engeller)
	game->map_floodfill[line][col] = 'X';
	
	// 4 yöne doğru yayıl
	fill(game, line + 1, col);
	fill(game, line, col + 1);
	fill(game, line - 1, col);
	fill(game, line, col - 1);
	
	// Tüm nesnelere ve çıkışa ulaşıldıysa tru (1) döner
	return (cols == game->score && exit);
}

/* Flood fill sürecini başlatan yardımcı fonksiyon */
static int	floodfill(t_game *game)
{
	int		line;
	int		col;
	int		valid;

	line = game->player_y; // Oyuncunun başlangıç y konumu
	col = game->player_x;  // Oyuncunun başlangıç x konumu
	valid = fill(game, line, col);
	return (valid);
}

/* Haritadaki yolun (path) geçerli olup olmadığını kontrol eden ana fonksiyon */
void	valid_path(t_game *game, int fd)
{
	int	is_valid;

	map_malloc_path(game, fd); // Geçici haritayı yükle
	is_valid = floodfill(game); // Yol kontrolünü yap
	if (!is_valid)
	{
		free_map_floodfill(game); // Belleği temizle
		close(fd);
		ft_exit("Error: Invalid path to on the map", game); // Hata ver
	}
	free_map_floodfill(game); // Temizle
}
