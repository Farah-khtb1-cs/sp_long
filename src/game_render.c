/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_render.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 07:19:46 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/26 07:32:25 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static void	display_moves(t_game *game)
{
	char	*prefix;

	prefix = "Moves: ";
	mlx_string_put(game->mlx, game->win, 10, 20, 0xFFFFFF, prefix);
}

static void	render_map_tiles(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			render_tile(game, x, y, game->map[y][x]);
			x++;
		}
		y++;
	}
}

void	render_game(t_game *game)
{
	mlx_clear_window(game->mlx, game->win);
	render_map_tiles(game);
	display_moves(game);
}
