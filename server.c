#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include "hashtable.h"
#include "common.h"

HashTable *db;

// Fonction exécutée par chaque thread (1 thread = 1 client)
void *handle_client(void *socket_desc) {
    int sock = *(int*)socket_desc;
    free(socket_desc); // On libère la mémoire du pointeur int
    
    char buffer[BUFFER_SIZE];
    int read_size;
    
    while( (read_size = recv(sock, buffer, BUFFER_SIZE, 0)) > 0 ) {
        buffer[read_size] = '\0';
        char cmd[10], key[50], val[50];
        char response[BUFFER_SIZE];
        
        // Parsing basique: SET key value, GET key, DEL key
        if (sscanf(buffer, "SET %s %s", key, val) == 2) {
            set_value(db, key, val);
            sprintf(response, "STORED %s:%s\n", key, val);
        }
        else if (sscanf(buffer, "GET %s", key) == 1) {
            char *res = get_value(db, key);
            if (res) sprintf(response, "VALUE %s\n", res);
            else strcpy(response, NOT_FOUND);
        }
        else if (sscanf(buffer, "DEL %s", key) == 1) {
            delete_value(db, key);
            strcpy(response, "DELETED\n");
        }
        else {
            strcpy(response, "UNKNOWN_CMD\n");
        }
        
        write(sock, response, strlen(response));
        memset(buffer, 0, BUFFER_SIZE);
    }
    
    close(sock);
    printf("Client déconnecté.\n");
    return NULL;
}

int main() {
    int server_sock, client_sock, *new_sock;
    struct sockaddr_in server, client;
    
    // 1. Initialisation DB
    db = create_table();
    
    // 2. Création Socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) { printf("Erreur Socket\n"); return 1; }
    
    // Option pour réutiliser le port tout de suite après fermeture
    int opt = 1;
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    
    // 3. Bind & Listen
    if(bind(server_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed"); return 1;
    }
    listen(server_sock, 3);
    
    printf("Mini-Redis démarré sur le port %d...\nEn attente de connexions...\n", PORT);
    
    int c = sizeof(struct sockaddr_in);
    while( (client_sock = accept(server_sock, (struct sockaddr *)&client, (socklen_t*)&c)) ) {
        printf("Nouveau client connecté !\n");
        
        pthread_t sniffer_thread;
        new_sock = malloc(1);
        *new_sock = client_sock;
        
        // CRÉATION D'UN THREAD PAR CLIENT
        if(pthread_create(&sniffer_thread, NULL, handle_client, (void*)new_sock) < 0) {
            perror("Erreur création thread");
            return 1;
        }
        // Detach permet au thread de libérer ses ressources seul quand il finit
        pthread_detach(sniffer_thread);
    }
    
    return 0;
}