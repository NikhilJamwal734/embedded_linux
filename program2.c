#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define FIFO_NAME "FIFO"

int main() {
    int fd;
    int number;

    // Create FIFO if not exists
    mkfifo(FIFO_NAME, 0666);

    printf("Enter a number: ");
    scanf("%d", &number);

    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    write(fd, &number, sizeof(int));
    close(fd);

    return 0;
}
