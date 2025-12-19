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
    #include <netdb.h>
    #include <unistd.h>
    typedef int socket_t;
    #define close_socket close
#endif

#define LISTENING_PORT 8080
#define MAX_BUFFER_SIZE 1024

int main() {
#ifdef _WIN32
    WSADATA wsa_instance;
    WSAStartup(MAKEWORD(2,2), &wsa_instance);
#endif

    socket_t udp_sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in local_endpoint;
    memset(&local_endpoint, 0, sizeof(local_endpoint));
    local_endpoint.sin_family = AF_INET;
    local_endpoint.sin_port = htons(LISTENING_PORT);
    local_endpoint.sin_addr.s_addr = INADDR_ANY;

    bind(udp_sock, (struct sockaddr*)&local_endpoint, sizeof(local_endpoint));

    printf("Servizio UDP attivo sulla porta %d\n", LISTENING_PORT);

    while (1) {
        struct sockaddr_in remote_endpoint;
        socklen_t remote_len = sizeof(remote_endpoint);
        char in_buf[MAX_BUFFER_SIZE];

        int bytes_rec = recvfrom(udp_sock, in_buf, MAX_BUFFER_SIZE, 0, (struct sockaddr*)&remote_endpoint, &remote_len);
        
        if (bytes_rec < 0) break;
        in_buf[bytes_rec] = '\0';

        if (strcmp(in_buf, "Hello") != 0) {
            char remote_ip[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &remote_endpoint.sin_addr, remote_ip, sizeof(remote_ip));

            char remote_hostname[NI_MAXHOST];
            if (getnameinfo((struct sockaddr*)&remote_endpoint, remote_len, remote_hostname, sizeof(remote_hostname), NULL, 0, 0) != 0) {
                strcpy(remote_hostname, "Sconosciuto");
            }

            printf("Messaggio da: %s [IP: %s]\n", remote_hostname, remote_ip);

            char out_buf[MAX_BUFFER_SIZE];
            int write_idx = 0;
            
            for (int read_idx = 0; in_buf[read_idx] != '\0'; read_idx++) {
                char current = in_buf[read_idx];
                char check = tolower(current);
                
                if (strchr("aeiou", check) == NULL) {
                    out_buf[write_idx++] = current;
                }
            }
            out_buf[write_idx] = '\0';

            sendto(udp_sock, out_buf, strlen(out_buf), 0, (struct sockaddr*)&remote_endpoint, remote_len);
        }
    }

    close_socket(udp_sock);

#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}