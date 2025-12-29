#include <stdio.h>
#include <winsock2.h>
#include <string.h>

#pragma comment(lib,"ws2_32.lib")

int main() {
    WSADATA wsa;
    SOCKET client_socket;
    struct sockaddr_in server;
    int server_len = sizeof(server);
    char buffer[1024];
    char server_name[100];
    struct hostent *hp;

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Errore nell'inizializzazione di Winsock\n");
        return 1;
    }

    printf("Inserisci il nome del server o l'IP (es. localhost): ");
    scanf("%s", server_name);

    hp = gethostbyname(server_name);
    if (hp == NULL) {
        printf("Errore: Impossibile risolvere il nome del server '%s'.\n", server_name);
        WSACleanup();
        return 1;
    }

    if((client_socket = socket(AF_INET, SOCK_DGRAM, 0)) == INVALID_SOCKET) {
        printf("Errore nella creazione della socket\n");
        WSACleanup();
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8888);

    memcpy(&server.sin_addr, hp->h_addr, hp->h_length);

    char handshake = 'H'; 
    sendto(client_socket, &handshake, 1, 0, (struct sockaddr *)&server, server_len);

    int letti = recvfrom(client_socket, buffer, 1024, 0, (struct sockaddr *)&server, &server_len);
    if(letti > 0) {
        buffer[letti] = '\0';
        printf("Server: %s\n", buffer);
    }

    char lettera;
    printf("Inserisci operazione (A=Add, S=Sottr, M=Moltipl, D=Div): ");
    scanf(" %c", &lettera);

    sendto(client_socket, &lettera, 1, 0, (struct sockaddr *)&server, server_len);

    letti = recvfrom(client_socket, buffer, 1024, 0, (struct sockaddr *)&server, &server_len);
    buffer[letti] = '\0';
    printf("Risposta Server: %s\n", buffer);

    if(strcmp(buffer, "TERMINE PROCESSO CLIENT") != 0) {
        int n1, n2, risultato;
        printf("Inserisci il primo intero: ");
        scanf("%d", &n1);
        printf("Inserisci il secondo intero: ");
        scanf("%d", &n2);

        sendto(client_socket, (char*)&n1, sizeof(int), 0, (struct sockaddr *)&server, server_len);
        sendto(client_socket, (char*)&n2, sizeof(int), 0, (struct sockaddr *)&server, server_len);

        recvfrom(client_socket, (char*)&risultato, sizeof(int), 0, (struct sockaddr *)&server, &server_len);
        printf("RISULTATO RICEVUTO DAL SERVER: %d\n", risultato);
    }

    closesocket(client_socket);
    WSACleanup();
    printf("\nClient terminato. Premere un tasto per uscire...");
    getchar(); getchar();
    return 0;
}
