#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_table.h"

static unsigned int hash(const char *key) {
    unsigned int h = 5381;
    while (*key) h = ((h << 5) + h) ^ (unsigned char)*key++;
    return h % HT_CAPACITY;
}

HashTable *ht_create(void) {
    HashTable *ht = calloc(1, sizeof(HashTable));
    return ht;
}

void ht_destroy(HashTable *ht) {
    for (int i = 0; i < HT_CAPACITY; i++) {
        HTEntry *e = ht->buckets[i];
        while (e) {
            HTEntry *next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
    }
    free(ht);
}

void ht_insert(HashTable *ht, const char *key, int value) {
    unsigned int idx = hash(key);
    HTEntry *e = ht->buckets[idx];

    while (e) {
        if (strcmp(e->key, key) == 0) {
            e->value = value;
            return;
        }
        e = e->next;
    }

    HTEntry *new_entry = malloc(sizeof(HTEntry));
    new_entry->key   = malloc(strlen(key) + 1);
    strcpy(new_entry->key, key);
    new_entry->value = value;
    new_entry->next  = ht->buckets[idx];
    ht->buckets[idx] = new_entry;
    ht->size++;
}

int ht_get(HashTable *ht, const char *key, int *out_value) {
    unsigned int idx = hash(key);
    HTEntry *e = ht->buckets[idx];
    while (e) {
        if (strcmp(e->key, key) == 0) {
            *out_value = e->value;
            return 1;
        }
        e = e->next;
    }
    return 0;
}

int ht_remove(HashTable *ht, const char *key) {
    unsigned int idx = hash(key);
    HTEntry *e = ht->buckets[idx];
    HTEntry *prev = NULL;

    while (e) {
        if (strcmp(e->key, key) == 0) {
            if (prev) prev->next = e->next;
            else ht->buckets[idx] = e->next;
            free(e->key);
            free(e);
            ht->size--;
            return 1;
        }
        prev = e;
        e = e->next;
    }
    return 0;
}

int ht_contains(HashTable *ht, const char *key) {
    int dummy;
    return ht_get(ht, key, &dummy);
}

void ht_print(HashTable *ht) {
    printf("HashTable [%d entries]:\n", ht->size);
    for (int i = 0; i < HT_CAPACITY; i++) {
        HTEntry *e = ht->buckets[i];
        if (e) {
            printf("  [%d]: ", i);
            while (e) {
                printf("(%s -> %d)", e->key, e->value);
                if (e->next) printf(" -> ");
                e = e->next;
            }
            printf("\n");
        }
    }
}
