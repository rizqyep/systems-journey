#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>


#define MAX_NAME 256
#define TABLE_SIZE 10

typedef struct person{
    char name[MAX_NAME];
    int age;
    struct person *next;
} person;

person * hash_table[TABLE_SIZE];

void init_hash_table(){
    for(int i =0; i < TABLE_SIZE ; i++){
        hash_table[i] = NULL;
    }
}


void print_table(){
    for(int i = 0 ; i < TABLE_SIZE ; i++){
        if(hash_table[i] == NULL){
            printf("\t%i\t---\n", i);
        }else{
            printf("\t%i\t%s\n", i, hash_table[i]->name);
        }
    }
}


unsigned int hash(char *name){
    int length = strnlen(name, MAX_NAME);
    unsigned int hash_value = 0;

    for(int i =0; i < length ;i++){
        hash_value+=name[i];
        hash_value = (hash_value * name[i]) % TABLE_SIZE;
    }

    return hash_value;
}

bool hash_table_insert(person *p){
    if(p == NULL) return false;
    int index = hash(p -> name);
    p->next = hash_table[index];
    hash_table[index] = p;
    return true;
}

// return NULL if not found and return person if found
person *hash_table_lookup (char *name){
    int index = hash(name);
    person *tmp = hash_table[index];
    while(tmp != NULL && strncmp(tmp->name, name, MAX_NAME) != 0){
        tmp = tmp->next;
    }
    return tmp;
}

person *hash_table_delete(char *name){
    int index = hash(name);
    person *tmp = hash_table[index];
    person *prev = NULL;
    while(tmp != NULL && strncmp(tmp->name, name, MAX_NAME) != 0){
        prev = tmp;
        tmp = tmp->next;
    }

    if(tmp != NULL) return NULL;
    if(prev == NULL){
        hash_table[index] = tmp->next;
    }else{
        prev->next = tmp->next;
    }
}

int main(){
    init_hash_table();

    person jors = {.name="Jors", .age=2};
    person big_g = {.name="Big G", .age=3};
    person giorgio = {.name = "Giorgio",.age=1};

    hash_table_insert(&jors);
    hash_table_insert(&big_g);
    hash_table_insert(&giorgio);

    print_table();

    person *jors_lookup = hash_table_lookup("Jors");
    if(jors_lookup){
        printf("Found! %s - %d", jors_lookup->name, jors_lookup->age);
    }

    person *deleted_giorgio = hash_table_delete("Giorgio");

    print_table();
    return 0;
}
