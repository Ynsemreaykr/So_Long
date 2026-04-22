/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 22:32:21 by yayiker           #+#    #+#             */
/*   Updated: 2025/04/06 23:15:33 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include "../minilibx/mlx.h"

/* XPM dosyalarını belleğe yükler ve oyun yapısındaki pointerlara atar */
void	put_images(t_game *game)
{
	int	len;

	len = 64; // Resimlerin boyutu (64x64 piksel)
	game->img.wall = mlx_xpm_file_to_image(game->mlx, WALL, &len, &len);
	game->img.player = mlx_xpm_file_to_image(game->mlx, CAT, &len, &len);
	game->img.floor = mlx_xpm_file_to_image(game->mlx, FLOOR, &len, &len);
	game->img.exit = mlx_xpm_file_to_image(game->mlx, BOX, &len, &len);
	game->img.collectible = mlx_xpm_file_to_image(game->mlx, SUSHI,
			&len, &len);
	game->img.on_box = mlx_xpm_file_to_image(game->mlx, ON_BOX, &len, &len);
}

/* Belirtilen karakter tipine göre ilgili resmi pencerenin (x, y) koordinatına çizer */
void	put_map(int x, int y, char c, t_game *game)
{
	if (c == '1') // Duvar
		mlx_put_image_to_window(game->mlx, game->win,
			game->img.wall, x * 64, y * 64);
	if (c == '0') // Zemin
		mlx_put_image_to_window(game->mlx, game->win,
			game->img.floor, x * 64, y * 64);
	if (c == 'P') // Oyuncu
		mlx_put_image_to_window(game->mlx, game->win,
			game->img.player, x * 64, y * 64);
	if (c == 'E') // Çıkış Kapısı
		mlx_put_image_to_window(game->mlx, game->win,
			game->img.exit, x * 64, y * 64);
	if (c == 'C') // Toplanabilir Nesne
		mlx_put_image_to_window(game->mlx, game->win,
			game->img.collectible, x * 64, y * 64);
	if (c == 'B') // Çıkış üzerindeki oyuncu
		mlx_put_image_to_window(game->mlx, game->win,
			game->img.on_box, x * 64, y * 64);
}

/* Harita üzerinde oyuncunun ('P') başlangıç koordinatlarını bulur ve kaydeder */
void	player_position(t_game *game)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (x < game->line)
	{
		while (y < game->col)
		{
			if (game->map[x][y] == 'P')
			{
				game->player_x = y;
				game->player_y = x;
			}
			y++;
		}
		y = 0;
		x++;
	}
}
