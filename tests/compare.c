#define _GNU_SOURCE
#include "../get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <string.h>

static int	same_lines(const char *path)
{
	int		fd = open(path, O_RDONLY);
	FILE	*file = fopen(path, "r");
	char	*expected = NULL;
	char	*line;
	size_t	size = 0;
	int		same = fd != -1 && file != NULL;

	while (same && getline(&expected, &size, file) != -1)
	{
		line = get_next_line(fd);
		same = line && strcmp(line, expected) == 0;
		free(line);
	}
	line = get_next_line(fd);
	same = same && line == NULL;
	free(line);
	free(expected);
	if (file)
		fclose(file);
	close(fd);
	return (same);
}

int	main(int count, char **paths)
{
	int	failed = 0;

	for (int i = 1; i < count; i++)
	{
		int	same = same_lines(paths[i]);

		printf("%-10s %s\n", same ? "same" : "DIFFERENT", paths[i]);
		failed += !same;
	}
	return (failed != 0);
}
