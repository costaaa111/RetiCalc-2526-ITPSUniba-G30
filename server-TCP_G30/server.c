#include <stdio.h>
#include <winsock2.h>

#pragma comment(lib,"ws2_32.lib")

int main() {

    WSADATA wsa;
    SOCKET server_socket, client_socket;
    struct sockaddr_in server, client;
    int c;

    printf("Inizializzazione Winsock...\n");
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Fallito. Errore: %d\n", WSAGetLastError());
        return 1;
    }

    if((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Impossibile creare la socket: %d\n", WSAGetLastError());
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);

    if(bind(server_socket, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR) {
        printf("Bind fallito: %d\n", WSAGetLastError());
        return 1;
    }

    listen(server_socket, 3);
    printf("Server avviato. In attesa di connessioni...\n");

    c = sizeof(struct sockaddr_in);

    while(1) {
        printf("\nPronto per un nuovo client...\n");

        client_socket = accept(server_socket, (struct sockaddr *)&client, &c);
        if (client_socket == INVALID_SOCKET) {
            printf("Accept fallita\n");
            continue;
        }
        printf("Client connesso.\n");

        char msg_benvenuto[] = "connessione avvenuta";
        send(client_socket, msg_benvenuto, strlen(msg_benvenuto), 0);

        char buffer[1024];
        int letti = recv(client_socket, buffer, 1024, 0);
        if(letti <= 0) {
            closesocket(client_socket);
            continue;
        }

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
        
        send(client_socket, risposta, strlen(risposta), 0);

        if(op_valida) {
            int n1, n2, res;
            
            recv(client_socket, (char*)&n1, sizeof(int), 0);
            recv(client_socket, (char*)&n2, sizeof(int), 0);
            
            switch(lettera) {
                case 'a': case 'A': res = n1 + n2; break;
                case 's': case 'S': res = n1 - n2; break;
                case 'm': case 'M': res = n1 * n2; break;
                case 'd': case 'D': res = (n2 != 0) ? n1 / n2 : 0; break;
            }

            send(client_socket, (char*)&res, sizeof(int), 0);
            printf("Operazione completata. Risultato inviato: %d\n", res);
        }

        closesocket(client_socket);
        printf("Connessione client chiusa.\n");
    }

    closesocket(server_socket);
    WSACleanup();
    return 0;
}