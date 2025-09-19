/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 07:21:40 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/26 07:32:56 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <stdio.h>
# include <string.h>
# include "minilibx-linux/mlx.h"

# define TILE_SIZE 32
# define ESC_KEY 65307
# define W_KEY 119
# define A_KEY 97
# define S_KEY 115
# define D_KEY 100
# define UP_KEY 65362
# define DOWN_KEY 65364
# define LEFT_KEY 65361
# define RIGHT_KEY 65363

typedef struct s_point
{
	int	x;
	int	y;
}	t_point;

typedef struct s_img
{
	void	*img;
	int		width;
	int		height;
}	t_img;

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	int		map_width;
	int		map_height;
	int		player_x;
	int		player_y;
	int		collectibles;
	int		collected;
	int		moves;
	t_img	player;
	t_img	wall;
	t_img	floor;
	t_img	collectible;
	t_img	exit;
}	t_game;

int		read_map(char *filename, t_game *game);
int		validate_map(t_game *game);
void	find_player_position(t_game *game);
int		count_collectibles(t_game *game);
int		check_valid_path(t_game *game);

int		init_game(t_game *game);
int		load_images(t_game *game);
void	render_game(t_game *game);
int		key_hook(int keycode, t_game *game);
int		close_game(t_game *game);

void	render_floor_tile(t_game *game, int pixel_x, int pixel_y);
void	render_collectible_tile(t_game *game, int pixel_x, int pixel_y);
void	render_exit_tile(t_game *game, int pixel_x, int pixel_y);
void	render_player_tile(t_game *game, int pixel_x, int pixel_y);
void	render_tile(t_game *game, int x, int y, char tile);

void	move_player(t_game *game, int new_x, int new_y);
int		is_valid_move(t_game *game, int x, int y);

void	ft_putstr(char *str);
void	ft_putnbr(int n);
int		ft_strlen(char *str);
char	*ft_strdup(char *s1);
char	*get_next_line(int fd);
void	free_map(char **map);
void	error_exit(t_game *game, char *message);

#endif
