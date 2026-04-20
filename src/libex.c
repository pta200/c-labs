#include <stdio.h>
#include <ctype.h>

int print_message(const char *msg) {
    printf("MSG: %s\n", msg);
    return 0;
}

int print_uppercase(const char *msg) {
    for (int i=0; msg[i] != '\0'; i++) {
        printf("%c", toupper(msg[i]));
    }
    printf("\n");
    return 0;
}

int print_lowercase(const char *msg) {
    for (int i=0; msg[i] != '\0'; i++) {
        printf("%c", tolower(msg[i]));
    }
    printf("\n");
    return 0;
}
