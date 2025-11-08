#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    char path[256];
    printf("Enter file path: ");
    scanf("%255s", path);

    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    off_t size = lseek(fd, 0, SEEK_END);
    if (size == 0) {
        printf("\n");
        close(fd);
        return 0;
    }

    char ch;
    for (off_t i = size - 1; i >= 0; i--) {
        lseek(fd, i, SEEK_SET);
        read(fd, &ch, 1);
        write(1, &ch, 1);
    }
    write(1, "\n", 1);
    close(fd);
    return 0;
}

