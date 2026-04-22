/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   end_game.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 22:29:01 by yayiker           #+#    #+#             */
/*   Updated: 2025/04/08 22:37:06 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include "../minilibx/mlx.h"
#include "../libft/libft.h"
#include <stdlib.h>

/* Harita matrisi için ayrılan belleği temizler */
static void	free_map(t_game *game)
{
	int	i;

	i = 0;
	while (game->map[i])
	{
		free(game->map[i]);
		i++;
	}
	free(game->map);
}

/* Yüklenen resimleri, MLX bağlantısını temizler ve programı kapatır */
void	free_img(t_game *game)
{
	mlx_destroy_image(game->mlx, game->img.exit);
	if (game->img.collectible)
		mlx_destroy_image(game->mlx, game->img.collectible);
	if (game->img.player)
		mlx_destroy_image(game->mlx, game->img.player);
	if (game->img.floor)
		mlx_destroy_image(game->mlx, game->img.floor);
	if (game->img.wall)
		mlx_destroy_image(game->mlx, game->img.wall);
	if (game->img.on_box)
		mlx_destroy_image(game->mlx, game->img.on_box);
	
	// MLX ekran bağlantısını yok et (Linux için)
	mlx_destroy_display(game->mlx);
	free_map(game); // Harita belleğini temizle
	free(game->mlx); // MLX pointer'ını temizle
	exit(0);
}

/* Hata mesajı yazdırır, harita belleğini temizler ve programdan çıkar */
void	ft_exit(char *s, t_game *game)
{
	ft_printf("%s\n", s);
	if (game->map[0])
		free_map(game);
	exit(0);
}

/* Flood fill algoritması için kullanılan geçici harita kopyasını temizler */
void	free_map_floodfill(t_game *game)
{
	int	i;

	i = 0;
	while (game->map_floodfill[i])
	{
		free(game->map_floodfill[i]);
		i++;
	}
	free(game->map_floodfill);
}

/* Pencere kapatıldığında çağrılır; pencereyi yok eder ve temizlik yapar */
int	close_window(t_game *game)
{
	mlx_destroy_window(game->mlx, game->win);
	free_img(game);
	free_map(game);
	exit(0);
}
