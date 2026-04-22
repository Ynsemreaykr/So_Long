/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 22:28:23 by yayiker           #+#    #+#             */
/*   Updated: 2025/04/06 23:23:08 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

/* Oyun içi nesnelerin XPM dosya yolları */
# define CAT "./images/cat.xpm"        // Oyuncu karakteri (Kedi)
# define SUSHI "./images/sushi.xpm"    // Toplanabilir nesne (Sushi)
# define BOX "./images/exit.xpm"       // Çıkış kapısı
# define WALL "./images/wall.xpm"      // Duvarlar
# define FLOOR "./images/floor.xpm"    // Zemin
# define ON_BOX "./images/on_box.xpm"  // Oyuncu çıkışın üzerindeyken görünecek resim

/* Tuş kodları (Linux/X11 standardı) */
# define W 119
# define A 97
# define S 115
# define D 100
# define ESC 65307

/* Resim pointerlarını tutan yapı */
typedef struct s_img
{
	void	*collectible; // Toplanabilir nesne resmi
	void	*player;       // Oyuncu resmi
	void	*floor;        // Zemin resmi
	void	*wall;         // Duvar resmi
	void	*exit;         // Çıkış resmi
	void	*on_box;       // Çıkış üzerindeki oyuncu resmi
}	t_img;

/* Genel oyun durumunu tutan ana yapı */
typedef struct s_game
{
	t_img	img;             // Resim yapısı
	void	*mlx;             // MinilibX bağlantı pointerı
	void	*win;             // Pencere pointerı
	char	**map;           // Ana harita verisi
	char	**map_floodfill; // Yol kontrolü için geçici harita
	char	temp;            // Geçici karakter saklama
	int		line;            // Harita satır sayısı
	int		col;             // Harita sütun sayısı
	int		exit;            // Çıkış sayısı kontrolü
	int		score;           // Toplanması gereken nesne sayısı
	int		player;          // Oyuncu sayısı kontrolü
	int		player_on_box;   // Oyuncu çıkışın üzerinde mi?
	int		player_y;        // Oyuncunun dikey konumu
	int		player_x;        // Oyuncunun yatay konumu
	int		end_game;        // Oyun bitti mi bayrağı
	int		move;            // Toplam hamle sayısı
}	t_game;

/* Fonksiyon Prototipleri */

// Argüman kontrolü (Dosya uzantısı .ber mi?)
void	check_args(char **argv);
// Harita bileşenlerinin (P, E, C) doğruluğunu kontrol eder
void	check_map(t_game *game);
// Haritanın dikdörtgen ve kapalı olup olmadığını kontrol eder
void	valid_map(t_game *game);
// Haritada geçerli bir yol (çıkışa ve tüm nesnelere) olup olmadığını kontrol eder
void	valid_path(t_game *game, int fd);
// Tüm harita doğrulamalarını başlatan ana fonksiyon
void	start_validations(t_game *game, int fd);
// Tuş vuruşlarını dinleyen ve işleyen fonksiyon
int		key_handler(int x, t_game *game);
// Harita dosyasını okuyup matrise aktaran fonksiyon
void	get_maps(t_game *game, int fd);
// XPM dosyalarını yükleyip pointerlara atayan fonksiyon
void	put_images(t_game *game);
// Haritadaki belirli bir koordinata uygun resmi çizen fonksiyon
void	put_map(int x, int y, char c, t_game *game);
// Haritanın sütun (genişlik) boyutunu hesaplar
int		get_col_size(int fd);
// Haritanın satır (yükseklik) boyutunu hesaplar
int		get_line_size(int fd);
// Haritayı pencereye çizen render fonksiyonu
int		render_img(t_game *game);
// Oyuncunun başlangıç koordinatlarını bulur
void	player_position(t_game *game);
// Pencere kapandığında belleği temizleyip çıkış yapan fonksiyon
int		close_window(t_game *game);
// Yüklenen resimleri bellekten temizler
void	free_img(t_game *game);
// Hata durumunda mesaj yazdırıp programı sonlandırır
void	ft_exit(char *s, t_game *game);
// Flood fill için ayrılan geçici hafızayı temizler
void	free_map_floodfill(t_game *game);

#endif
