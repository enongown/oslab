#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Duplicate fd into stdout (1)
    if (dup2(fd, STDOUT_FILENO) < 0) {
        perror("dup2");
        return 1;
    }

    // Now printf will go to output.txt instead of terminal
    printf("Hello, dup system call!\n");

    close(fd); // can close original fd safely
    return 0;
}
