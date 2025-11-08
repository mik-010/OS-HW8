#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
    const char *fname = "numbers.txt";
    int fd = open(fname, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open"); return 1; }

    for (int i = 1; i <= 10; i++) {
        char buf[8];
        int len = snprintf(buf, sizeof(buf), "%d\n", i);
        write(fd, buf, len);
    }
    close(fd);

    fd = open(fname, O_RDWR);
    if (fd < 0) { perror("open"); return 1; }

    off_t offset = 0;
    char c;
    int newline_count = 0;
    while (read(fd, &c, 1) == 1) {
        if (c == '\n') newline_count++;
        if (newline_count == 3) break; 
        offset++;
    }

    off_t pos = lseek(fd, offset + 1, SEEK_SET);
    char rest[1024];
    ssize_t rest_len = read(fd, rest, sizeof(rest));
    lseek(fd, offset, SEEK_SET);

    write(fd, "100\n", 4);
    write(fd, rest, rest_len);
    close(fd);

    fd = open(fname, O_RDONLY);
    char buf[1024];
    ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0)
        write(1, buf, n);
    close(fd);
    return 0;
}

