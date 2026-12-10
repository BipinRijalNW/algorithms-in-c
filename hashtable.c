#include "hashtable.h"

#include <stdlib.h>

static int bucket_of(int key)
{
    int b = key % HT_BUCKETS;
    return (b < 0) ? b + HT_BUCKETS : b;
}

void ht_init(HashTable *ht)
{
    for (int i = 0; i < HT_BUCKETS; i++)
        ht->buckets[i] = NULL;
}

int ht_put(HashTable *ht, int key, int value)
{
    int b = bucket_of(key);
    for (HashNode *node = ht->buckets[b]; node; node = node->next) {
        if (node->key == key) {
            node->value = value;           /* update an existing key */
            return 1;
        }
    }
    HashNode *node = (HashNode *)malloc(sizeof(HashNode));
    if (!node)
        return 0;
    node->key = key;
    node->value = value;
    node->next = ht->buckets[b];
    ht->buckets[b] = node;
    return 1;
}

int ht_get(const HashTable *ht, int key, int *out)
{
    for (HashNode *node = ht->buckets[bucket_of(key)]; node; node = node->next) {
        if (node->key == key) {
            *out = node->value;
            return 1;
        }
    }
    return 0;
}

int ht_contains(const HashTable *ht, int key)
{
    int dummy;
    return ht_get(ht, key, &dummy);
}

int ht_remove(HashTable *ht, int key)
{
    int b = bucket_of(key);
    HashNode **link = &ht->buckets[b];
    while (*link) {
        if ((*link)->key == key) {
            HashNode *dead = *link;
            *link = dead->next;
            free(dead);
            return 1;
        }
        link = &(*link)->next;
    }
    return 0;
}

void ht_free(HashTable *ht)
{
    for (int i = 0; i < HT_BUCKETS; i++) {
        HashNode *node = ht->buckets[i];
        while (node) {
            HashNode *next = node->next;
            free(node);
            node = next;
        }
        ht->buckets[i] = NULL;
    }
}
