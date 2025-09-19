/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 07:20:47 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/26 07:31:57 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static void	flood_fill(char **map_copy, t_point pos, t_point size)
{
	if (pos.x < 0 || pos.x >= size.x || pos.y < 0 || pos.y >= size.y)
		return ;
	if (map_copy[pos.y][pos.x] == '1' || map_copy[pos.y][pos.x] == 'V')
		return ;
	map_copy[pos.y][pos.x] = 'V';
	flood_fill(map_copy, (t_point){pos.x + 1, pos.y}, size);
	flood_fill(map_copy, (t_point){pos.x - 1, pos.y}, size);
	flood_fill(map_copy, (t_point){pos.x, pos.y + 1}, size);
	flood_fill(map_copy, (t_point){pos.x, pos.y - 1}, size);
}

static char	**copy_map(t_game *game)
{
	char	**map_copy;
	int		i;

	map_copy = malloc(sizeof(char *) * (game->map_height + 1));
	if (!map_copy)
		return (NULL);
	i = 0;
	while (i < game->map_height)
	{
		map_copy[i] = ft_strdup(game->map[i]);
		if (!map_copy[i])
		{
			free_map(map_copy);
			return (NULL);
		}
		i++;
	}
	map_copy[i] = NULL;
	return (map_copy);
}

static int	check_reachable(char **map_copy, t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (i < game->map_height)
	{
		j = 0;
		while (j < game->map_width)
		{
			if (map_copy[i][j] == 'C' || map_copy[i][j] == 'E')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	check_valid_path(t_game *game)
{
	char	**map_copy;
	int		result;

	map_copy = copy_map(game);
	if (!map_copy)
		return (0);
	flood_fill(map_copy, (t_point){game->player_x, game->player_y},
		(t_point){game->map_width, game->map_height});
	result = check_reachable(map_copy, game);
	free_map(map_copy);
	return (result);
}
