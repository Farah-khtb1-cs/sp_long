/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fel-khat <fel-khat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 07:20:13 by fel-khat          #+#    #+#             */
/*   Updated: 2025/08/26 07:32:10 by fel-khat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static char	*read_line_simple(int fd)
{
	char	*line;
	char	buffer;
	int		size;
	int		bytes_read;

	line = malloc(256);
	if (!line)
		return (NULL);
	size = 0;
	bytes_read = read(fd, &buffer, 1);
	while (bytes_read > 0 && buffer != '\n' && size < 255)
	{
		line[size] = buffer;
		size++;
		bytes_read = read(fd, &buffer, 1);
	}
	if (size == 0 && bytes_read <= 0)
	{
		free(line);
		return (NULL);
	}
	line[size] = '\0';
	return (line);
}

static int	count_map_lines(char *filename)
{
	int		fd;
	int		lines;
	char	*line;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (0);
	lines = 0;
	line = read_line_simple(fd);
	while (line != NULL)
	{
		lines++;
		free(line);
		line = read_line_simple(fd);
	}
	close(fd);
	return (lines);
}

static char	**allocate_map_memory(int height)
{
	char	**map;

	map = malloc(sizeof(char *) * (height + 1));
	if (!map)
		return (NULL);
	map[height] = NULL;
	return (map);
}

static int	read_map_lines(int fd, t_game *game)
{
	int		i;
	char	*line;

	i = 0;
	while (i < game->map_height)
	{
		line = read_line_simple(fd);
		if (line == NULL)
			break ;
		game->map[i] = line;
		if (i == 0)
			game->map_width = ft_strlen(line);
		i++;
	}
	return (1);
}

int	read_map(char *filename, t_game *game)
{
	int		fd;

	game->map_height = count_map_lines(filename);
	if (game->map_height == 0)
		return (0);
	game->map = allocate_map_memory(game->map_height);
	if (!game->map)
		return (0);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (0);
	read_map_lines(fd, game);
	close(fd);
	return (1);
}
