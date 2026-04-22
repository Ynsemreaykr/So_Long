/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 22:59:30 by yayiker           #+#    #+#             */
/*   Updated: 2025/04/06 23:25:26 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include <fcntl.h>
#include "../minilibx/mlx.h"
#include <unistd.h>
#include "../libft/libft.h"

/* Harita ve oyun değişkenlerini başlangıç değerlerine sıfırlar */
static void	start_map(t_game *game)
{
	game->player_x = 0;
	game->player_y = 0;
	game->player_on_box = 0;
	game->exit = 0;
	game->player = 0;
	game->line = 0;
	game->col = 0;
	game->end_game = 0;
	game->move = 1;
}

/* Haritayı açar, boyutlarını hesaplar ve doğrulamaları başlatır */
static void	initialize_game(t_game *game, char **argv)
{
	int	fd;
	int	fd_x;
	int	fd_y;
	int	fd_map;

	// Dosyayı farklı işlemler için birden fazla kez açıyoruz (boyut ve içerik okuma)
	fd_x = open(argv[1], O_RDONLY);
	fd_y = open(argv[1], O_RDONLY);
	fd_map = open(argv[1], O_RDONLY);
	
	check_args(argv);          // .ber uzantısı kontrolü
	start_map(game);           // Değişkenleri sıfırla
	game->line = get_line_size(fd_y); // Satır sayısını al
	game->col = get_col_size(fd_x);   // Sütun sayısını al
	
	fd = open(argv[1], O_RDONLY);
	get_maps(game, fd);        // Haritayı matrise oku
	start_validations(game, fd_map); // Harita kurallarını kontrol et (P, E, C, Duvarlar, Yol)
	
	close(fd_x);
	close(fd_y);
	close(fd);
	close(fd_map);
}

/* MLX kütüphanesini başlatır, pencere açar ve olay dinleyicilerini kurar */
static void	start_game(t_game *game)
{
	game->mlx = mlx_init();
	// Her bir kare 64x64 pikseldir
	game->win = mlx_new_window(game->mlx, game->col * 64,
			game->line * 64, "So_long");
	
	/* Olay Yakalayıcılar (Hooks) */
	// 02: KeyPress, Tuşa basıldığında key_handler çalışır
	mlx_hook(game->win, 02, 1L, key_handler, game);
	// 17: DestroyNotify (Kapatma düğmesi), close_window çalışır
	mlx_hook(game->win, 17, 1L << 17, close_window, game);
	
	put_images(game); // XPM resimlerini yükle
	render_img(game); // İlk görüntüyü ekrana çiz
	mlx_loop(game->mlx); // MLX ana döngüsünü başlat (pencereyi açık tutar)
}

/* Programın ana giriş noktası */
int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(game)); // Yapıyı sıfırla
	if (argc != 2)
	{
		ft_printf("Error: Invalid argument input\n");
		return (0);
	}
	initialize_game(&game, argv); // Oyun verilerini hazırla
	player_position(&game);       // Oyuncunun yerini bul
	start_game(&game);            // Oyunu başlat
}
