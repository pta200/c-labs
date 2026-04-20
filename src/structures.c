#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>


typedef struct Person {
    char *name;
    int age;
    int height;
    int weight;
} Person;


Person *create_person(char *name, int age, int height, int weight) {
    Person *human = malloc(sizeof(Person));
    assert(human != NULL);

    human->name = strdup(name);
    human->age = age;
    human->height = height;
    human->weight = weight;

    return human;
}

void destroy_person(Person *human) {
    assert(human != NULL);
    free(human->name);
    free(human);
}

void print_person(Person *human){

    printf("Name %s\n", human->name);
    printf("\tAge: %d\n", human->age);
    printf("\tHeight: %d\n", human->height);
    printf("\tWeight: %d\n", human->weight);
}

int main (int argc, char *argv[]){

    Person *foo = create_person("Foo Man", 11, 5, 120);
    Person *bar = create_person("Bar Man", 20, 6, 220);

    printf("Foo is at address %p\n", foo);
    print_person(foo);

    printf("Bar is at address %p\n", bar);
    print_person(bar);

    foo->age +=20;
    foo->weight -=10;
    print_person(foo);

    bar->age +=20;
    bar->weight -=10;
    print_person(bar);

    destroy_person(foo);
    destroy_person(bar);
    return 0;
}