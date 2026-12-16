
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include "main.h"

/**
 * close_file - Closes a file descriptor
 * @fd: The file descriptor to close
 */
void close_file(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copy_data - Copies data from one file to another
 * @fd_from: Source file descriptor
 * @fd_to: Destination file descriptor
 * @file_from: Source file name
 * @file_to: Destination file name
 */
void copy_data(int fd_from, int fd_to, char *file_from, char *file_to)
{
	char buffer[1024];
	int bytes_read, bytes_written, total_written;

	while ((bytes_read = read(fd_from, buffer, 1024)) > 0)
	{
		total_written = 0;

		while (total_written < bytes_read)
		{
			bytes_written = write(fd_to, buffer + total_written,
					      bytes_read - total_written);
			if (bytes_written <= 0)
			{
				dprintf(STDERR_FILENO, "Error: Can't write to %s\n",
					file_to);
				close_file(fd_from);
				close_file(fd_to);
				exit(99);
			}
			total_written += bytes_written;
		}
	}

	if (bytes_read == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n",
			file_from);
		close_file(fd_from);
		close_file(fd_to);
		exit(98);
	}
}

/**
 * main - Copies the content of a file to another file
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: 0 on success
 */
int main(int argc, char *argv[])
{
	int fd_from, fd_to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	fd_from = open(argv[1], O_RDONLY);
	if (fd_from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n",
			argv[1]);
		exit(98);
	}

	fd_to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		close_file(fd_from);
		exit(99);
	}

	copy_data(fd_from, fd_to, argv[1], argv[2]);

	close_file(fd_from);
	close_file(fd_to);

	return (0);
}
