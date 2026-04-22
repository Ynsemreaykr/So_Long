/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_validations.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 22:34:00 by yayiker           #+#    #+#             */
/*   Updated: 2025/04/06 23:25:00 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

/* Tüm harita doğrulama süreçlerini (karakter kontrolü, şekil ve yol) sırasıyla başlatır */
void	start_validations(t_game *game, int fd)
{
	check_map(game);      // P, E, C sayıları doğru mu?
	valid_map(game);      // Dikdörtgen mi ve duvarlar kapalı mı?
	valid_path(game, fd); // Oyuncu her yere ulaşabiliyor mu?
}
