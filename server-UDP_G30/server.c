#include <stdio.h>
#include <winsock2.h>

#pragma comment(lib,"ws2_32.lib")

int main() {
    WSADATA wsa;
    SOCKET server_socket;
    struct sockaddr_in server, client;
    int client_len, letti;
    char buffer[1024];


    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Errore Winsock\n");
        return 1;
    }


    if((server_socket = socket(AF_INET, SOCK_DGRAM, 0)) == INVALID_SOCKET) {
        printf("Errore Socket\n");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);

    if(bind(server_socket, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR) {
        printf("Bind fallito\n");
        return 1;
    }
    printf("Server UDP avviato sulla porta 8888.\n");

    client_len = sizeof(client);


    while(1) {
        printf("\nIn attesa di pacchetti...\n");


        letti = recvfrom(server_socket, buffer, 1024, 0, (struct sockaddr *)&client, &client_len);
        if(letti == SOCKET_ERROR) continue;

        printf("Client contattato. Invio benvenuto.\n");


        char msg[] = "connessione avvenuta";
        sendto(server_socket, msg, strlen(msg), 0, (struct sockaddr*)&client, client_len);

        
        letti = recvfrom(server_socket, buffer, 1024, 0, (struct sockaddr *)&client, &client_len);
        if(letti < 0) continue;

        char lettera = buffer[0];
        char risposta[100];
        int op_valida = 1;

        switch(lettera) {
            case 'a': case 'A': strcpy(risposta, "ADDIZIONE"); break;
            case 's': case 'S': strcpy(risposta, "SOTTRAZIONE"); break;
            case 'm': case 'M': strcpy(risposta, "MOLTIPLICAZIONE"); break;
            case 'd': case 'D': strcpy(risposta, "DIVISIONE"); break;
            default: 
                strcpy(risposta, "TERMINE PROCESSO CLIENT");
                op_valida = 0;
        }

        sendto(server_socket, risposta, strlen(risposta), 0, (struct sockaddr*)&client, client_len);

        if(op_valida) {
            int n1, n2, res;
            
            recvfrom(server_socket, (char*)&n1, sizeof(int), 0, (struct sockaddr *)&client, &client_len);
            recvfrom(server_socket, (char*)&n2, sizeof(int), 0, (struct sockaddr *)&client, &client_len);
            
            switch(lettera) {
                case 'a': case 'A': res = n1 + n2; break;
                case 's': case 'S': res = n1 - n2; break;
                case 'm': case 'M': res = n1 * n2; break;
                case 'd': case 'D': res = (n2 != 0) ? n1 / n2 : 0; break;
            }

            sendto(server_socket, (char*)&res, sizeof(int), 0, (struct sockaddr*)&client, client_len);
            printf("Risultato %d inviato al client.\n", res);
        }
        
    }

    closesocket(server_socket);
    WSACleanup();
    return 0;
}