/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 07:19:37 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/26 07:32:29 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static int	load_image(t_game *game, t_img *img, char *path)
{
	img->img = mlx_xpm_file_to_image(game->mlx, path,
			&img->width, &img->height);
	if (!img->img)
		return (0);
	return (1);
}

int	load_images(t_game *game)
{
	if (!load_image(game, &game->player, "textures/player.xpm"))
		return (0);
	if (!load_image(game, &game->wall, "textures/wall.xpm"))
		return (0);
	if (!load_image(game, &game->floor, "textures/floor.xpm"))
		return (0);
	if (!load_image(game, &game->collectible, "textures/collectible.xpm"))
		return (0);
	if (!load_image(game, &game->exit, "textures/exit.xpm"))
		return (0);
	return (1);
}

int	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	game->win = mlx_new_window(game->mlx,
			game->map_width * TILE_SIZE,
			game->map_height * TILE_SIZE,
			"so_long");
	if (!game->win)
		return (0);
	if (!load_images(game))
		return (0);
	return (1);
}

int	close_game(t_game *game)
{
	if (game->player.img)
		mlx_destroy_image(game->mlx, game->player.img);
	if (game->wall.img)
		mlx_destroy_image(game->mlx, game->wall.img);
	if (game->floor.img)
		mlx_destroy_image(game->mlx, game->floor.img);
	if (game->collectible.img)
		mlx_destroy_image(game->mlx, game->collectible.img);
	if (game->exit.img)
		mlx_destroy_image(game->mlx, game->exit.img);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	free_map(game->map);
	exit(0);
}
