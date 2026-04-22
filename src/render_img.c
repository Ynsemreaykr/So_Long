/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_img.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42kocaeli.com.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 22:33:41 by yayiker           #+#    #+#             */
/*   Updated: 2025/04/06 22:33:42 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

/* Haritadaki her bir karakter için ilgili resmi pencereye çizer */
int	render_img(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	// Harita matrisini satır satır dolaş
	while (y < game->line)
	{
		x = 0;
		// Her satırdaki sütunları dolaş
		while (x < game->col)
		{
			// Mevcut karakteri (0, 1, P, E, C, B) ve koordinatlarını kullanarak çizim yap
			put_map(x, y, game->map[y][x], game);
			x++;
		}
		y++;
	}
	return (0);
}
