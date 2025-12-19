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
    #include <netdb.h>
    #include <unistd.h>
    typedef int socket_t;
    #define close_socket close
#endif

#define BUFFER_MAX 1024

int main() {
#ifdef _WIN32
    WSADATA wsa_inst;
    WSAStartup(MAKEWORD(2,2), &wsa_inst);
#endif

    socket_t udp_client = socket(AF_INET, SOCK_DGRAM, 0);

    char target_host[256];
    int target_port;

    printf("Inserisci nome host: ");
    fgets(target_host, sizeof(target_host), stdin);
    
    char *nl_ptr = strchr(target_host, '\n');
    if (nl_ptr) *nl_ptr = '\0';

    printf("Inserisci porta server: ");
    scanf("%d", &target_port);
    while(getchar() != '\n');

    struct addrinfo addr_hints, *addr_res = NULL;
    memset(&addr_hints, 0, sizeof(addr_hints));
    addr_hints.ai_family = AF_INET;
    addr_hints.ai_socktype = SOCK_DGRAM;

    if (getaddrinfo(target_host, NULL, &addr_hints, &addr_res) != 0) {
        printf("Impossibile risolvere l'hostname\n");
        return 1;
    }

    struct sockaddr_in dest_addr;
    memcpy(&dest_addr, addr_res->ai_addr, sizeof(struct sockaddr_in));
    dest_addr.sin_port = htons(target_port);
    freeaddrinfo(addr_res);

    char *handshake_msg = "Hello";
    sendto(udp_client, handshake_msg, strlen(handshake_msg), 0, (struct sockaddr*)&dest_addr, sizeof(dest_addr));

    char msg_buffer[BUFFER_MAX];
    printf("Inserisci stringa: ");
    fgets(msg_buffer, BUFFER_MAX, stdin);
    
    nl_ptr = strchr(msg_buffer, '\n');
    if (nl_ptr) *nl_ptr = '\0';

    sendto(udp_client, msg_buffer, strlen(msg_buffer), 0, (struct sockaddr*)&dest_addr, sizeof(dest_addr));

    struct sockaddr_in sender_info;
    socklen_t sender_len = sizeof(sender_info);
    
    int received_bytes = recvfrom(udp_client, msg_buffer, BUFFER_MAX, 0, (struct sockaddr*)&sender_info, &sender_len);
    
    if (received_bytes > 0) {
        msg_buffer[received_bytes] = '\0';

        char sender_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &sender_info.sin_addr, sender_ip, sizeof(sender_ip));

        char sender_name[NI_MAXHOST];
        if (getnameinfo((struct sockaddr*)&sender_info, sender_len, sender_name, sizeof(sender_name), NULL, 0, 0) != 0) {
            strcpy(sender_name, "N/A");
        }

        printf("Stringa %s\nRicevuta dal server nome:%s\nIndirizzo:%s\n", msg_buffer, sender_name, sender_ip);
    }

    close_socket(udp_client);

#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}