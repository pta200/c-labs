# include <stdio.h>
# include <stdlib.h>

//arrays "decay" into pointers when passed to functions so use MACRO
#define LEN(x) (sizeof(x) / sizeof((x)[0]))

void print_array(int ages[], char *names[], int count) {
    for (int i=0; i < count; i++) {
        printf("%s has %d years alive.\n", names[i], ages[i] );
    }
}

int main (int argc, char *argv[]) {

    int ages[] = {23, 12, 11, 89, 2};

    int *extra_ages = (int[]){1, 2, 3, 4, 5}; 

    int *more_ages = malloc(5 * sizeof(int));
    more_ages[0] = 11;
    more_ages[1] = 12;
    more_ages[2] = 13;
    more_ages[3] = 14;
    more_ages[4] = 15;



    char *names[] = {
        "Alan", "dave", "Josh", "John", "Lisa"
    };

    int count = LEN(ages);
    // printf("size of ages is %d\n", sizeof(ages));
    printf("length of ages is %d\n", count);
    for (int i=0; i < count; i++) {
        printf("%s has %d years alive.\n", names[i], extra_ages[i] );
    }

    print_array(ages, names, count);
    

    printf("---\n");
    int *cur_age = ages;
    char **cur_name = names;

    for (int i=0; i < count; i++) {
        printf("%s is %d years old.\n",
            *(cur_name + i), *(cur_age + i));
    }

    for (int i = 0; i < count; i++) {
        printf("%s is %d years old again.\n", cur_name[i], cur_age[i]);
    }

    for (int i = 0; i < count; i++) {
        printf("%s is %p years old again.\n", cur_name[i], (void *)&cur_age[i]);
    }
    return 0;
}