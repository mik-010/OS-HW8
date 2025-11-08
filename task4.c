#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
    const char *fname = "log.txt";
    int fd = open(fname, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) { perror("open"); return 1; }

    char line[256];
    printf("Enter a log line: ");
    ssize_t len = read(0, line, sizeof(line)-1);
    if (len < 0) { perror("read"); close(fd); return 1; }

    if (line[len-1] == '\n') line[len-1] = '\0';
    else line[len] = '\0';

    char buf[512];
    int pid = getpid();
    snprintf(buf, sizeof(buf), "PID=%d: %s\n", pid, line);

    write(fd, buf, strlen(buf));

    off_t pos = lseek(fd, 0, SEEK_CUR);
    printf("New file offset: %ld\n", (long)pos);

    /*
      Although O_APPEND pushes each write to go to the file’s end,
      the kernel still tracks a logical offset per file descriptor.
      lseek(fd, 0, SEEK_CUR) shows this value even though
      the actual writes are appended atomically.
    */

    close(fd);
    return 0;
}

