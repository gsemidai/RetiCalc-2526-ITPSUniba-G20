#include <stdio.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    typedef SOCKET socket_t;
    typedef int socklen_t;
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

    socket_t listen_sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in host_addr;
    memset(&host_addr, 0, sizeof(host_addr));
    host_addr.sin_family = AF_INET;
    host_addr.sin_port = htons(SERVER_PORT);
    host_addr.sin_addr.s_addr = INADDR_ANY;

    bind(listen_sock, (struct sockaddr*)&host_addr, sizeof(host_addr));
    listen(listen_sock, 5);

    printf("Server in ascolto sulla porta %d...\n", SERVER_PORT);

    while (1) {
        struct sockaddr_in remote_addr;
        socklen_t addr_len = sizeof(remote_addr);

        socket_t conn_sock = accept(listen_sock, (struct sockaddr*)&remote_addr, &addr_len);

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &remote_addr.sin_addr, client_ip, sizeof(client_ip));
        printf("Ricevuti dati dal client con indirizzo: %s\n", client_ip);

        char temp_buffer[BUFFER_MAX];
        recv(conn_sock, temp_buffer, BUFFER_MAX, 0);

        char msg_buffer[BUFFER_MAX];
        int bytes_read = recv(conn_sock, msg_buffer, BUFFER_MAX - 1, 0);
        
        if (bytes_read > 0) {
            msg_buffer[bytes_read] = '\0';
            printf("Stringa ricevuta: %s\n", msg_buffer);

            char output_buffer[BUFFER_MAX];
            int write_idx = 0;
            
            for (int read_idx = 0; msg_buffer[read_idx] != '\0'; read_idx++) {
                char current_char = msg_buffer[read_idx];
                char lower_char = tolower(current_char);
                
                if (strchr("aeiou", lower_char) == NULL) {
                    output_buffer[write_idx++] = current_char;
                }
            }
            output_buffer[write_idx] = '\0';

            send(conn_sock, output_buffer, strlen(output_buffer), 0);
        }

        close_socket(conn_sock);
    }

#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}