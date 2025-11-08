#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define BUF_SIZE 4096

int main() {
    char path1[256], path2[256];
    printf("First file path: ");
    scanf("%255s", path1);
    printf("Second file path: ");
    scanf("%255s", path2);

    int fd1 = open(path1, O_RDONLY);
    int fd2 = open(path2, O_RDONLY);
    if (fd1 < 0 || fd2 < 0) { perror("open"); return 1; }

    unsigned char buf1[BUF_SIZE], buf2[BUF_SIZE];
    ssize_t n1, n2;
    off_t pos = 0;

    while (1) {
        n1 = read(fd1, buf1, BUF_SIZE);
        n2 = read(fd2, buf2, BUF_SIZE);
        if (n1 < 0 || n2 < 0) { perror("read"); return 1; }
        if (n1 == 0 && n2 == 0) break;

        ssize_t min = n1 < n2 ? n1 : n2;
        for (ssize_t i = 0; i < min; i++) {
            if (buf1[i] != buf2[i]) {
                printf("Difference at byte %ld\n", (long)(pos + i));
                close(fd1); close(fd2);
                return 1;
            }
        }

        if (n1 != n2) {
            printf("Difference at byte %ld\n", (long)(pos + min));
            close(fd1); close(fd2);
            return 1;
        }

        pos += min;
    }

    printf("Files are identical\n");
    close(fd1);
    close(fd2);
    return 0;
}

