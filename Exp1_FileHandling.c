#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    int fd = open("system.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
    char buffer[100];
    const char *system_text = "Hello using system calls\n";
    ssize_t bytes_read;
    size_t remaining = strlen(system_text);
    const char *cursor = system_text;

    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    while (remaining > 0) {
        ssize_t written = write(fd, cursor, remaining);
        if (written == -1) {
            if (errno == EINTR) continue;
            perror("Error writing to file");
            close(fd);
            return 1;
        }
        cursor += written;
        remaining -= (size_t)written;
    }

    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("Error seeking file");
        close(fd);
        return 1;
    }

    bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    if (bytes_read == -1) {
        perror("Error reading file");
        close(fd);
        return 1;
    }
    buffer[bytes_read] = '\0';
    printf("System Call Output: %s\n", buffer);
    if (close(fd) == -1) {
        perror("Error closing file");
        return 1;
    }

    FILE *fp = fopen("api.txt", "w+");
    if (fp == NULL) {
        perror("Error opening API file");
        return 1;
    }
    if (fprintf(fp, "Hello using C API\n") < 0 || ferror(fp)) {
        perror("Error writing API file");
        fclose(fp);
        return 1;
    }
    rewind(fp);
    if (fgets(buffer, sizeof(buffer), fp) == NULL) {
        perror("Error reading API file");
        fclose(fp);
        return 1;
    }
    printf("API Output: %s", buffer);
    if (fclose(fp) == EOF) {
        perror("Error closing API file");
        return 1;
    }
    return 0;
}
