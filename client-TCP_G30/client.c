#include <stdio.h>
#include <winsock2.h>

#pragma comment(lib,"ws2_32.lib")

int main() {
    WSADATA wsa;
    SOCKET client_socket;
    struct sockaddr_in server;
    char buffer[1024];

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) return 1;

    if((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Errore socket\n");
        return 1;
    }


    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(8888);

    if (connect(client_socket, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Errore connessione\n");
        return 1;
    }

    int letti = recv(client_socket, buffer, 1024, 0);
    if(letti > 0) {
        buffer[letti] = '\0';
        printf("Server: %s\n", buffer);
    }

    char lettera;
    printf("Inserisci operazione (A, S, M, D): ");
    scanf(" %c", &lettera);
    send(client_socket, &lettera, 1, 0);

    letti = recv(client_socket, buffer, 1024, 0);
    buffer[letti] = '\0';
    printf("Operazione scelta: %s\n", buffer);

    if(strcmp(buffer, "TERMINE PROCESSO CLIENT") != 0) {
        int n1, n2, risultato;
        
        printf("Inserisci due interi: ");
        scanf("%d %d", &n1, &n2);

        send(client_socket, (char*)&n1, sizeof(int), 0);
        send(client_socket, (char*)&n2, sizeof(int), 0);

        recv(client_socket, (char*)&risultato, sizeof(int), 0);
        printf("Risultato ricevuto dal server: %d\n", risultato);
    } else {
        printf("Chiusura per operazione non valida.\n");
    }

    closesocket(client_socket);
    WSACleanup();
    return 0;
}