#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "common.h"

int main() {
    int sock;
    struct sockaddr_in server;
    char message[BUFFER_SIZE], server_reply[BUFFER_SIZE];
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connexion échouée"); return 1;
    }
    
    printf("Connecté au serveur Mini-Redis !\n");
    printf("Commandes : SET key val | GET key | DEL key\n");
    
    while(1) {
        printf("> ");
        fgets(message, BUFFER_SIZE, stdin);
        
        if(send(sock, message, strlen(message), 0) < 0) {
            printf("Erreur envoi\n"); return 1;
        }
        
        if(recv(sock, server_reply, BUFFER_SIZE, 0) < 0) break;
        printf("Serveur: %s", server_reply);
        memset(server_reply, 0, BUFFER_SIZE);
    }
    
    close(sock);
    return 0;
}