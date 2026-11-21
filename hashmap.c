#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"

struct row{
    char *value;
};

typedef struct {
    struct row *r;

    size_t capacity;
} HashTableStr;

HashTableStr * new_hashtable_str() {
    HashTableStr *ht;
    ht->capacity = 0;
    ht->r = calloc(sizeof(char *), sizeof(char *));
    return ht;
}


int powi(int x, int y) {
    if (y == 0) return 1;
    if (y == 1) return x;

    int res = x;
    for(int i = 1; i < y; i++) {
        res = res * x;
    }

    return res;
}


int character_folding_hash_fn(size_t chunk_size, char *key) {
    if (strcmp(key, "") == 0) {
        return -1;
    }
    int result = -1;

    size_t count;
    char **split = ghell_split_string(key, 2, &count);

    unsigned int sum = 0; 
    for (int i = 0; i < count; i++) {
        int su = 0;
        for (int j = 0; j < strlen(split[i]); j++) {
            int ic = (int)split[i][j];
            if (j > 0) {
                ic = (ic * powi(256, j));
            }
            su += ic;
        }
        sum += su;
    }

    result = sum % 100;
    return result;
}


int hash_fn(char * k) {
    return character_folding_hash_fn(2, k);
}


int set(HashTableStr* ht, char *k, char *v) {
    if (!ht) {
        return -1;
    }
    int idx = hash_fn(k);
    
    struct row* r = &ht->r[idx];
    r->value = v;
    ht->r[idx] = *r;
    
    ht->capacity++;
    return 1;
}

int del(HashTableStr* ht, char *k) {
    // removes element by key from hashmap
    return 1;
}

char * get(HashTableStr* ht, char *k) {
    if (!ht) {
        return NULL;
    }

    int idx = hash_fn(k);
    struct row r = ht->r[idx];
    if (r.value == NULL) {
        return NULL;
    }

    return r.value;
}

// TODO: rm b4 merging
int main() {
    HashTableStr * ht = new_hashtable_str();
    // set(ht, "key", "value");
    char * v = get(ht, "key");
    if (!v) {
        printf("not found");
    } else {
        printf("%s\n", v);
    }
}