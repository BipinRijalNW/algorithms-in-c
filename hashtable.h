#ifndef HASHTABLE_H
#define HASHTABLE_H

/* Hash table with separate chaining. Keys are integers; the bucket is
   key mod HT_BUCKETS (made safe for negative keys). */

#define HT_BUCKETS 16

typedef struct HashNode {
    int key;
    int value;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode *buckets[HT_BUCKETS];
} HashTable;

void ht_init(HashTable *ht);
int ht_put(HashTable *ht, int key, int value);     /* insert or update; 1 on success */
int ht_get(const HashTable *ht, int key, int *out);/* 1 if found */
int ht_contains(const HashTable *ht, int key);
int ht_remove(HashTable *ht, int key);            /* 1 if a key was removed */
void ht_free(HashTable *ht);

#endif
