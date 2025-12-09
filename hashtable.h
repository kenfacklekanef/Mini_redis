#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <pthread.h>

// Structure pour gérer les collisions (Chaînage)
typedef struct Node {
    char key[50];
    char value[50];
    struct Node *next;
} Node;

// La Table de Hachage protégée par un Mutex (Verrou)
typedef struct HashTable {
    Node *buckets[100];
    pthread_mutex_t lock; // CRUCIAL EN M1 : Protection mémoire
} HashTable;

HashTable* create_table();
void set_value(HashTable *ht, char *key, char *value);
char* get_value(HashTable *ht, char *key);
void delete_value(HashTable *ht, char *key);
void free_table(HashTable *ht);

#endif