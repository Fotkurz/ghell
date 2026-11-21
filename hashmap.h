#ifndef HASHMAP_H
#define HASHMAP_H

typedef struct {
    char **table;
} HashTableStr;

int set(HashTableStr* hm, char *k, char *v);
int del(HashTableStr* hm, char *k);
char * get(HashTableStr* hm, char *k);

#endif