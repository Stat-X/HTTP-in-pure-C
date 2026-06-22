#ifdef __linux__
    #include <arpa/inet.h>
    #include <unistd.h>
#elif __WIN32
    #include <winsock2.h>
#else
    #warning "net.h: platform not supported"
#endif


#if defined(__linux) || defined(__WIN32)

#include "net.h"
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

typedef enum error_t {
    WINSOCK_ERR = -1,
    SOCKET_ERR  = -2,
    SETOPT_ERR  = -3, 
    PARSE_ERR   = -4,
    BIND_ERR    = -5,
    LISTEN_ERR  = -6,
    CONN_ERR    = -7
} error_t;

static int _parse_adress(char *adress, char *ipv4, char *port);

int listen_net(char *adress)
{
#ifdef __WIN32
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        return WINSOCK_ERR;
    }     
#endif

    int listener = socket(AF_INET, SOCK_STREAM, 0);

    if (listener < 0) {
        return SOCKET_ERR;
    }
    

    if ((setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &(const char){1}, sizeof(int))) < 0) {
        return SETOPT_ERR;
    }
        
    char ipv4[16];
    char port[6];

    if ((_parse_adress(adress, ipv4, port)) != 0) {
         return PARSE_ERR;
    }
       
    struct sockaddr_in  addr;
    memset(&addr, '\0', sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(atoi(port));
    addr.sin_addr.s_addr = inet_addr(ipv4);


    if (bind(listener, (struct sockaddr*) &addr, sizeof(addr)) != 0) {
        return BIND_ERR;
    }

    if ((listen(listener, SOMAXCONN) != 0)) {
        return LISTEN_ERR;
    }

    return listener;

} 

/*-----------------------------------------------------------------------------------------------------------*/
int accept_net(int listener)
{
    return accept(listener, NULL, NULL);
}
/*-----------------------------------------------------------------------------------------------------------*/
int connect_net(char *adress)
{
#ifdef __WIN32
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        return WINSOCK_ERR;
    }     
#endif

    int conn = socket(AF_INET, SOCK_STREAM, 0);
    if (conn < 0) {
        return SOCKET_ERR;
    }

    char ipv4[16];
    char port[6];

    if ((_parse_adress(adress, ipv4, port)) != 0) {
         return PARSE_ERR;
    }
       
    struct sockaddr_in  addr;
    memset(&addr, '\0', sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(atoi(port));
    addr.sin_addr.s_addr = inet_addr(ipv4);

    if (connect(conn, (struct sockaddr*) &addr, sizeof(addr)) != 0) {
        return CONN_ERR;
    }

    return conn;

}
/*-----------------------------------------------------------------------------------------------------------*/
int close_net(int conn)
{
    #ifdef __linux__
        return close(conn);
    #elif __WIN32
        return closesocket(conn);
    #endif
}
/*-----------------------------------------------------------------------------------------------------------*/
static int _parse_adress(char* adress, char* ipv4, char* port)
{   
    size_t i = 0, j = 0;

    for (; adress[i]!=':'; i++) {
        if (adress[i]=='\0') {
            return 1;
        }

        if (i>=15) {
            return 2;
        }
        ipv4[i] = adress[i];
    }
    ipv4[i] = '\0';
    
    i++;
    for (; adress[i] != '\0'; i++, j++) {
            if (j>=5) {
                return 3;
            }
        port[j] = adress[i];
    }
    port[j] = '\0';

    return 0;
}


/*-----------------------------------------------------------------------------------------------------------*/
int send_net(int conn, char *buffer, size_t size)
{
    return send(conn, buffer, (int)size, 0);
}
/*-----------------------------------------------------------------------------------------------------------*/
int recv_net(int conn, char *buffer, size_t size)
{
    return recv(conn, buffer, (int)size, 0);
}
/*-----------------------------------------------------------------------------------------------------------*/
#endif