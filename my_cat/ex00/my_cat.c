#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    char buffer[1024];
    int i = 1, fd, bytes;

    if (argc < 2) {
        write(2, "Usage: ./my_cat <file1> [file2 ...]\n", 37);
        return 1;
    }

    while (i < argc) {
        fd = open(argv[i], O_RDONLY);
        if (fd < 0) {
            write(2, "Error opening file\n", 20);
            i++;
            continue;
        }

        while ((bytes = read(fd, buffer, 1024)) > 0)
            write(1, buffer, bytes);

        close(fd);
        i++;
    }

    return 0;
}
