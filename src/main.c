/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 07:19:53 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/26 07:32:19 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include <stddef.h>

void	ft_bzero(void *s, size_t n)
{
	size_t			i;
	unsigned char	*ptr;

	ptr = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		ptr[i] = 0;
		i++;
	}
}

int	main(int argc, char **argv)
{
	t_game	game;

	ft_bzero(&game, sizeof(t_game));
	if (argc != 2)
	{
		ft_putstr("Error\nUsage: ./so_long <map.ber>\n");
		return (1);
	}
	if (!read_map(argv[1], &game))
		error_exit(&game, "Error\nFailed to read map\n");
	if (!validate_map(&game))
		error_exit(&game, "Error\nInvalid map\n");
	if (!init_game(&game))
		error_exit(&game, "Error\nFailed to initialize game\n");
	mlx_key_hook(game.win, key_hook, &game);
	mlx_hook(game.win, 17, 0, close_game, &game);
	render_game(&game);
	mlx_loop(game.mlx);
	return (0);
}
