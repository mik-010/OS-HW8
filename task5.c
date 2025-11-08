#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
    const char *fname = "sparse.bin";
    int fd = open(fname, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open"); return 1; }

    write(fd, "START", 5);
    lseek(fd, 1024*1024, SEEK_CUR); 
    write(fd, "END", 3);
    close(fd);

    fd = open(fname, O_RDONLY);
    off_t size = lseek(fd, 0, SEEK_END);
    printf("Apparent file size: %ld bytes\n", (long)size);
    close(fd);

    /*
      This file reserves space logically (file size > disk usage),
      but no real disk blocks are allocated for the “hole”.
      Hence `du sparse.bin` shows much smaller space than `ls -l`.
    */
    return 0;
}

