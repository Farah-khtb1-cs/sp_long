/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 07:21:01 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/26 07:31:54 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	render_floor_tile(t_game *game, int pixel_x, int pixel_y)
{
	mlx_put_image_to_window(game->mlx, game->win,
		game->floor.img, pixel_x, pixel_y);
}

void	render_collectible_tile(t_game *game, int pixel_x, int pixel_y)
{
	render_floor_tile(game, pixel_x, pixel_y);
	mlx_put_image_to_window(game->mlx, game->win,
		game->collectible.img, pixel_x, pixel_y);
}

void	render_exit_tile(t_game *game, int pixel_x, int pixel_y)
{
	render_floor_tile(game, pixel_x, pixel_y);
	mlx_put_image_to_window(game->mlx, game->win,
		game->exit.img, pixel_x, pixel_y);
}

void	render_player_tile(t_game *game, int pixel_x, int pixel_y)
{
	render_floor_tile(game, pixel_x, pixel_y);
	mlx_put_image_to_window(game->mlx, game->win,
		game->player.img, pixel_x, pixel_y);
}

void	render_tile(t_game *game, int x, int y, char tile)
{
	int	pixel_x;
	int	pixel_y;

	pixel_x = x * TILE_SIZE;
	pixel_y = y * TILE_SIZE;
	if (tile == '1')
		mlx_put_image_to_window(game->mlx, game->win,
			game->wall.img, pixel_x, pixel_y);
	else if (tile == '0')
		render_floor_tile(game, pixel_x, pixel_y);
	else if (tile == 'C')
		render_collectible_tile(game, pixel_x, pixel_y);
	else if (tile == 'E')
		render_exit_tile(game, pixel_x, pixel_y);
	else if (tile == 'P')
		render_player_tile(game, pixel_x, pixel_y);
}
