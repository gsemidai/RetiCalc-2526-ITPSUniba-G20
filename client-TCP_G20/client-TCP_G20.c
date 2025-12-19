#include <stdio.h>
#include <string.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    typedef SOCKET socket_t;
    #define close_socket closesocket
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    typedef int socket_t;
    #define close_socket close
#endif

#define SERVER_PORT 8080
#define BUFFER_MAX 1024

int main() {
#ifdef _WIN32
    WSADATA wsa_data;
    WSAStartup(MAKEWORD(2,2), &wsa_data);
#endif

    socket_t network_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in target_addr;
    memset(&target_addr, 0, sizeof(target_addr));
    target_addr.sin_family = AF_INET;
    target_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &target_addr.sin_addr);

    connect(network_socket, (struct sockaddr*)&target_addr, sizeof(target_addr));

    char *initial_msg = "Hello";
    send(network_socket, initial_msg, strlen(initial_msg), 0);

    char msg_buffer[BUFFER_MAX];
    printf("Digita il messaggio da inviare: ");
    fgets(msg_buffer, BUFFER_MAX, stdin);

    char *newline_ptr = strchr(msg_buffer, '\n');
    if (newline_ptr) *newline_ptr = '\0';

    send(network_socket, msg_buffer, strlen(msg_buffer), 0);

    int bytes_received = recv(network_socket, msg_buffer, BUFFER_MAX - 1, 0);
    
    if (bytes_received > 0) {
        msg_buffer[bytes_received] = '\0';
        printf("Risposta ricevuta: %s\n", msg_buffer);
    }

    close_socket(network_socket);

#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}