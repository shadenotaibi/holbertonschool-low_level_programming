#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <elf.h>

/**
 * print_osabi - Prints the OS/ABI of an ELF header
 * @buf: The buffer holding the ELF header
 */
void print_osabi(unsigned char *buf)
{
	printf("  %-35s", "OS/ABI:");
	switch (buf[7])
	{
	case 0:
		printf("UNIX - System V\n");
		break;
	case 1:
		printf("UNIX - HP-UX\n");
		break;
	case 2:
		printf("UNIX - NetBSD\n");
		break;
	case 3:
		printf("UNIX - GNU\n");
		break;
	case 6:
		printf("UNIX - Solaris\n");
		break;
	case 9:
		printf("UNIX - FreeBSD\n");
		break;
	case 12:
		printf("UNIX - OpenBSD\n");
		break;
	default:
		printf("<unknown: %x>\n", buf[7]);
	}
}

/**
 * print_type - Prints the type of an ELF file
 * @buf: The buffer holding the ELF header
 */
void print_type(unsigned char *buf)
{
	int type;

	if (buf[5] == 2)
		type = buf[17];
	else
		type = buf[16];
	printf("  %-35s", "Type:");
	switch (type)
	{
	case 0:
		printf("NONE (None)\n");
		break;
	case 1:
		printf("REL (Relocatable file)\n");
		break;
	case 2:
		printf("EXEC (Executable file)\n");
		break;
	case 3:
		printf("DYN (Shared object file)\n");
		break;
	case 4:
		printf("CORE (Core file)\n");
		break;
	default:
		printf("<unknown: %x>\n", type);
	}
}

/**
 * print_entry - Prints the entry point address of an ELF file
 * @buf: The buffer holding the ELF header
 */
void print_entry(unsigned char *buf)
{
	int size, i;
	unsigned long entry = 0;

	if (buf[4] == 1)
		size = 4;
	else
		size = 8;
	if (buf[5] == 2)
	{
		for (i = 24; i <= 24 + size - 1; i++)
			entry = entry * 256 + buf[i];
	}
	else
	{
		for (i = 24 + size - 1; i >= 24; i--)
			entry = entry * 256 + buf[i];
	}
	printf("  %-35s", "Entry point address:");
	printf("0x%lx\n", entry);
}

/**
 * print_magic - Prints the magic bytes of an ELF header
 * @buf: The buffer holding the ELF header
 */
void print_magic(unsigned char *buf)
{
	int i;

	printf("  Magic:   ");
	for (i = 0; i < 16; i++)
	{
		printf("%02x", buf[i]);
		if (i != 15)
			printf(" ");
	}
	printf("\n");
}

/**
 * print_class - Prints the class of an ELF file
 * @buf: The buffer holding the ELF header
 */
void print_class(unsigned char *buf)
{
	printf("  %-35s", "Class:");
	if (buf[4] == 1)
		printf("ELF32\n");
	if (buf[4] == 2)
		printf("ELF64\n");
}

/**
 * print_data - Prints the data encoding of an ELF file
 * @buf: The buffer holding the ELF header
 */
void print_data(unsigned char *buf)
{
	printf("  %-35s", "Data:");
	if (buf[5] == 1)
		printf("2's complement, little endian\n");
	if (buf[5] == 2)
		printf("2's complement, big endian\n");
}

/**
 * print_version - Prints the version, OS/ABI and ABI version
 * @buf: The buffer holding the ELF header
 */
void print_version(unsigned char *buf)
{
	printf("  %-35s", "Version:");
	printf("%d", buf[6]);
	if (buf[6] == EV_CURRENT)
		printf(" (current)");
	printf("\n");
	print_osabi(buf);
	printf("  %-35s", "ABI Version:");
	printf("%d\n", buf[8]);
}

/**
 * main - Displays the information in the header of an ELF file
 * @argc: The number of arguments
 * @argv: The array of arguments
 *
 * Return: 0 on success, exits with 98 on error
 */
int main(int argc, char *argv[])
{
	int fd, n;
	unsigned char buf[32];

	if (argc != 2)
	{
		dprintf(STDERR_FILENO, "Usage: elf_header elf_filename\n");
		exit(98);
	}
	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't open file %s\n", argv[1]);
		exit(98);
	}
	n = read(fd, buf, 32);
	if (n != 32)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n",
			 argv[1]);
		exit(98);
	}
	if (buf[0] != 0x7f || buf[1] != 'E' || buf[2] != 'L' || buf[3] != 'F')
	{
		dprintf(STDERR_FILENO, "Error: %s is not an ELF file\n",
			 argv[1]);
		exit(98);
	}
	close(fd);
	printf("ELF Header:\n");
	print_magic(buf);
	print_class(buf);
	print_data(buf);
	print_version(buf);
	print_type(buf);
	print_entry(buf);
	return (0);
}
