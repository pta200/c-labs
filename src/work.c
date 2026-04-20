#include <stdio.h>

/* This is a comment*/
int main(int argc, char *argv[]) {
    // int distance = 100;

    // this is also a comment
    // printf("You are %d miles away.\n", distance);


    // int age = 10;
    // int height = 72;

    // printf("I am %d years old.\n", age);
    // printf("I am %d inches tall.\n", height);



    // if (argc == 1) {
    //     printf("You on have one argument");
    // } else if (argc > 1 || argc < 4) {
    //     printf("Here are your arguments");
    //     for (int i = 0; i < argc; i++) {
    //         printf("%s is your argument.\n", argv[i]);
    //     }
       
    // }
    // int i = 0;
    // while (i < 25) {
    //     printf("%d", i);
    //     i++;
    // }
    
    //  printf("\n");

    char name[4] = { 'a', 'b'};

    printf("name each: %c %c %c %c\n",
        name[0], name[1], name[2], name[3]);

    printf("name is %s\n", name);

    char *last_name = "AUDIBERTI";
    printf("last name is %s\n", last_name);

    return 0;
}