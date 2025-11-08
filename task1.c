#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#define BUF_SIZE 4096

int main() {
    char src[256], dst[256];
    printf("Source file path: ");
    scanf("%255s", src);
    printf("Destination file path: ");
    scanf("%255s", dst);

    int fd_in = open(src, O_RDONLY);
    if (fd_in < 0) {
        perror("open source");
        exit(1);
    }

    int fd_out = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_out < 0) {
        perror("open dest");
        close(fd_in);
        exit(1);
    }

    ssize_t nread, nwritten;
    char buf[BUF_SIZE];
    long total = 0;

    while ((nread = read(fd_in, buf, BUF_SIZE)) > 0) {
        nwritten = write(fd_out, buf, nread);
        if (nwritten != nread) {
            perror("write");
            close(fd_in);
            close(fd_out);
            exit(1);
        }
        total += nread;
    }

    if (nread < 0) perror("read");

    printf("Copied %ld bytes.\n", total);
    close(fd_in);
    close(fd_out);
    return 0;
}

