#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
    const char *fname = "data.txt";
    const char *text = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    int fd = open(fname, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, text, 26);
    close(fd);

    fd = open(fname, O_RDWR);
    off_t size = lseek(fd, 0, SEEK_END);
    printf("Original size: %ld bytes\n", (long)size);

    if (ftruncate(fd, 10) < 0) {
        perror("ftruncate");
        exit(1);
    }

    size = lseek(fd, 0, SEEK_END);
    printf("New size: %ld bytes\n", (long)size);

    lseek(fd, 0, SEEK_SET);
    char buf[64] = {0};
    read(fd, buf, sizeof(buf));
    printf("Remaining content: \"%s\"\n", buf);

    close(fd);
    return 0;
}

