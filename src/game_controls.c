/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_controls.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 07:19:25 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/26 07:32:34 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

int	is_valid_move(t_game *game, int x, int y)
{
	if (x < 0 || x >= game->map_width || y < 0 || y >= game->map_height)
		return (0);
	if (game->map[y][x] == '1')
		return (0);
	return (1);
}

void	move_player(t_game *game, int new_x, int new_y)
{
	if (!is_valid_move(game, new_x, new_y))
		return ;
	if (game->map[new_y][new_x] == 'E' &&
		game->collected != game->collectibles)
		return ;
	game->map[game->player_y][game->player_x] = '0';
	if (game->map[new_y][new_x] == 'C')
		game->collected++;
	else if (game->map[new_y][new_x] == 'E' &&
		game->collected == game->collectibles)
	{
		ft_putstr("Congratulations! You won!\n");
		ft_putstr("Total moves: ");
		ft_putnbr(game->moves + 1);
		ft_putstr("\n");
		close_game(game);
	}
	game->player_x = new_x;
	game->player_y = new_y;
	game->map[new_y][new_x] = 'P';
	game->moves++;
	ft_putstr("Moves: ");
	ft_putnbr(game->moves);
	ft_putstr("\n");
	render_game(game);
}

int	key_hook(int keycode, t_game *game)
{
	if (keycode == ESC_KEY)
		close_game(game);
	else if (keycode == W_KEY || keycode == UP_KEY)
		move_player(game, game->player_x, game->player_y - 1);
	else if (keycode == S_KEY || keycode == DOWN_KEY)
		move_player(game, game->player_x, game->player_y + 1);
	else if (keycode == A_KEY || keycode == LEFT_KEY)
		move_player(game, game->player_x - 1, game->player_y);
	else if (keycode == D_KEY || keycode == RIGHT_KEY)
		move_player(game, game->player_x + 1, game->player_y);
	return (0);
}
