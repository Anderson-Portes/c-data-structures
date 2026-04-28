#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#define HT_CAPACITY 64

typedef struct HTEntry {
    char *key;
    int   value;
    struct HTEntry *next;
} HTEntry;

typedef struct {
    HTEntry *buckets[HT_CAPACITY];
    int size;
} HashTable;

HashTable *ht_create(void);
void       ht_destroy(HashTable *ht);
void       ht_insert(HashTable *ht, const char *key, int value);
int        ht_get(HashTable *ht, const char *key, int *out_value);
int        ht_remove(HashTable *ht, const char *key);
int        ht_contains(HashTable *ht, const char *key);
void       ht_print(HashTable *ht);

#endif
