# get_next_line

A C function that hands you a file one line at a time. Call it again and you get the next line, until there are none left.

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd = open("README.md", O_RDONLY);
	char	*line;

	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

Save that as `main.c` next to the other files, then:

```sh
cc -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o lines
./lines
```

`BUFFER_SIZE` is how many bytes it reads at once. Any size works, even 1. The result is always the same, only the speed changes.

## How it works

The function reads one buffer after another and keeps the pieces in a linked list until one of them contains a line break. Then it joins the pieces into a single line. Whatever came after the line break stays in a `static` list, which survives until the next call.

The `_bonus` files keep one list per file, so you can read from up to 1024 files in turn without mixing them up.

## Check it

[`tests/compare.c`](tests/compare.c) reads files with this function and with the system's own `getline`, and compares every line:

```sh
cc -D BUFFER_SIZE=1 tests/compare.c get_next_line.c get_next_line_utils.c -o compare
./compare README.md get_next_line.c
```

## Good reading

- [read(2)](https://manpages.debian.org/read.2) and [getline(3)](https://manpages.debian.org/getline.3), the two functions this one stands between
- [Storage duration in C](https://en.cppreference.com/w/c/language/storage_duration), for what `static` really does

Written for the get_next_line project at 1337, the 42 school in Morocco.
