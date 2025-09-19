/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 07:20:38 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/26 07:32:01 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static int	check_walls(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map_height)
	{
		j = 0;
		while (j < game->map_width)
		{
			if (i == 0 || i == game->map_height - 1
				|| j == 0 || j == game->map_width - 1)
			{
				if (game->map[i][j] != '1')
					return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

static int	check_rectangular(t_game *game)
{
	int	i;

	i = 0;
	while (i < game->map_height)
	{
		if (ft_strlen(game->map[i]) != game->map_width)
			return (0);
		i++;
	}
	return (1);
}

static void	count_element(t_game *game, char c, int *player, int *exit)
{
	if (c == 'P')
		(*player)++;
	else if (c == 'E')
		(*exit)++;
	else if (c == 'C')
		game->collectibles++;
}

static int	check_elements(t_game *game)
{
	int	i;
	int	j;
	int	player_count;
	int	exit_count;

	player_count = 0;
	exit_count = 0;
	game->collectibles = 0;
	i = 0;
	while (i < game->map_height)
	{
		j = 0;
		while (j < game->map_width)
		{
			count_element(game, game->map[i][j], &player_count, &exit_count);
			if (game->map[i][j] != '0' && game->map[i][j] != '1' &&
				game->map[i][j] != 'P' && game->map[i][j] != 'E' &&
				game->map[i][j] != 'C')
				return (0);
			j++;
		}
		i++;
	}
	return (player_count == 1 && exit_count == 1 && game->collectibles >= 1);
}

int	validate_map(t_game *game)
{
	if (!check_rectangular(game))
		return (0);
	if (!check_walls(game))
		return (0);
	if (!check_elements(game))
		return (0);
	find_player_position(game);
	if (!check_valid_path(game))
		return (0);
	game->collected = 0;
	game->moves = 0;
	return (1);
}
