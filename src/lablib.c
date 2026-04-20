# include <stdio.h>
# include <stdlib.h>
# include <errno.h>

void exit_app(const char *message) {
    if (errno) {
        perror(message);
    } else {
        printf("Error is: %s", message);
    }
    exit(1);
}