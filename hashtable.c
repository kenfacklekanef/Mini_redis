#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashtable.h"
#include "common.h"

// Fonction de hachage simple (djb2)
unsigned long hash(char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; 
    return hash % HASH_SIZE;
}

HashTable* create_table() {
    HashTable *ht = malloc(sizeof(HashTable));
    for(int i=0; i<HASH_SIZE; i++) ht->buckets[i] = NULL;
    pthread_mutex_init(&ht->lock, NULL); // Init du verrou
    return ht;
}

void set_value(HashTable *ht, char *key, char *value) {
    unsigned long index = hash(key);
    
    // VERROUILLAGE : Un seul thread écrit à la fois
    pthread_mutex_lock(&ht->lock);
    
    Node *entry = ht->buckets[index];
    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            strcpy(entry->value, value); // Mise à jour
            pthread_mutex_unlock(&ht->lock); // DÉVERROUILLAGE
            return;
        }
        entry = entry->next;
    }
    
    // Nouvelle entrée
    Node *new_node = malloc(sizeof(Node));
    strcpy(new_node->key, key);
    strcpy(new_node->value, value);
    new_node->next = ht->buckets[index];
    ht->buckets[index] = new_node;
    
    pthread_mutex_unlock(&ht->lock);
}

char* get_value(HashTable *ht, char *key) {
    unsigned long index = hash(key);
    // Lecture : On pourrait utiliser un rwlock, mais mutex simple pour l'exemple
    pthread_mutex_lock(&ht->lock);
    
    Node *entry = ht->buckets[index];
    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            pthread_mutex_unlock(&ht->lock);
            return entry->value;
        }
        entry = entry->next;
    }
    
    pthread_mutex_unlock(&ht->lock);
    return NULL;
}

void delete_value(HashTable *ht, char *key) {
    unsigned long index = hash(key);
    pthread_mutex_lock(&ht->lock);
    
    Node *entry = ht->buckets[index];
    Node *prev = NULL;
    
    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            if (prev == NULL) ht->buckets[index] = entry->next;
            else prev->next = entry->next;
            free(entry);
            pthread_mutex_unlock(&ht->lock);
            return;
        }
        prev = entry;
        entry = entry->next;
    }
    pthread_mutex_unlock(&ht->lock);
}