#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "net.h"
#include "http.h"

#define HTTP_CAP 50


static HTTPreq _new_req(void);
static void _parse_req(HTTPreq* http_req, char* buffer, size_t size);
static void _null_req(HTTPreq* req);
static void _switch_http(HTTP *http, int conn, HTTPreq *req);


HTTP *new_http(const char *adress) {
    HTTP* http = malloc(sizeof(HTTP));

    if (http == NULL)
        return NULL;

    http->host = adress;
    http->cap = (size_t)HTTP_CAP;
    http->len = (size_t)0;
    http->ht = init_hash_table(STRING,DECIMAL,(size_t)(http->cap) * 2);
   

    if (http->ht == NULL) {
        free(http);
        fprintf(stderr, "ERROR OF INITIALIZATION OF A HASHTABLE!");
        return NULL;
    }

    http->funcs = (void(**)(int, HTTPreq*))malloc(sizeof(void(*)(int, HTTPreq*))*http->cap);

    if (http->funcs == NULL) {
        fprintf(stderr, "ERROR OF CREATING OF http->funcs");
        free_table(http->ht);
        free(http);
        return NULL;
    }

    return http;
}


void free_http(HTTP *http) {
    free(http->funcs);
    free_table(http->ht);
    free(http);
}


int8_t listen_http(HTTP *http) {
    int listener = listen_net(http->host);

    if (listener < 0) {
        fprintf(stderr, "LISTENER INIT ERROR!");
        return -1;
    }

    while(1) {
        int conn = accept_net(listener);
        if (conn < 0) {
            continue;
        }
        
        HTTPreq req = _new_req();
        while(1) {
            char buff[BUFSIZ] = {0};
            int recvd_bytes = recv_net(conn, buff, BUFSIZ);

            if (recvd_bytes < 0) {
                break;
            }
            _parse_req(&req, buff, recvd_bytes);

            if (recvd_bytes != BUFSIZ) {
                break;
            }     
        }
        _switch_http(http, conn, &req);
        close_net(conn);
    }

    close_net(listener);
    return 0;
}


static void _parse_req(HTTPreq* http_req, char* buffer, size_t size) {

    printf("\n\n%s\n\n", buffer);


    for (size_t i = 0; i<size; i++) {

        switch(http_req->state) {
            case 0:
                if (buffer[i] == ' ' || http_req->index == METHOD_SIZE - 1) {
                    http_req->method[http_req->index] = '\0';
                    _null_req(http_req);
                    continue;
                }
                http_req->method[http_req->index] = buffer[i];
                break;

            case 1:
                if (buffer[i] == ' ' || http_req->index == PATH_SIZE - 1) {
                    http_req->path[http_req->index] = '\0';
                    _null_req(http_req);
                    continue;
                }
                http_req->path[http_req->index] = buffer[i];
                break;

            case 2:
                if (buffer[i] == '\n' || http_req->index == PROTO_SIZE - 1) {
                    http_req->proto[http_req->index] = '\0';
                    _null_req(http_req);
                    continue;
                }
                http_req->proto[http_req->index] = buffer[i];
                break;
        }

        http_req->index += 1;
    }
}

// GET /about/2 
static void _switch_http(HTTP *http, int conn, HTTPreq *req) {
    int index;
    if (!element_is_in_table(http->ht, string(req->path))) {
        char buffer[PATH_SIZE];
        strcpy(buffer, req->path);
        size_t i = strlen(req->path);

        if (i == 0) {
            //fprintf(stderr, "ERROR: The is not in request!\n");
            strcpy(req->path, "404");
            _switch_http(http, conn, req);
            return;
        }
        buffer[i] = '\0';
        for (; i>0 && buffer[i] != '/'; i--) {
                buffer[i] = '\0';
            }
            buffer[i] = '\0';

        if (!element_is_in_table(http->ht, string(buffer))) {
            //fprintf(stderr, "ERROR: The is not in request!\n");
            strcpy(req->path, "404");
            _switch_http(http, conn, req);
            return;
        } 

        index = find_element_in_table(http->ht, string(buffer))->data.val.decimal;
        http->funcs[index](conn, req);
        return;

    }
    index = find_element_in_table(http->ht, string(req->path))->data.val.decimal;
    http->funcs[index](conn, req);
    return;
}




void handle_http(HTTP *http, char *path, void(*func)(int, HTTPreq*)) {
    insert_to_ht(http->ht, string(path), decimal(http->len));
    http->funcs[http->len] = func;
    http->len++;
    if (http->len == http->cap) {
        http->cap <<= 1;
        http->funcs = (void(**)(int, HTTPreq*))realloc(http->funcs, sizeof(void(*)(int, HTTPreq*))*http->cap);
        if (http->funcs == NULL) {
            fprintf(stderr, "REALLOC ERROR");
            return;
        }
    }
}


void parsehtml_http(int conn, char *filename, int status_code) {
    char buffer[BUFSIZ];
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        strcpy(buffer,
            "HTTP/1.1 500 Internal Server Error\r\n"
            "Content-Type: text/plain; charset=utf-8\r\n"
            "Connection: close\r\n"
            "\r\n"
            "Internal Server Error");
        send_net(conn, buffer, strlen(buffer));
        return;
    }

    if (status_code == 404) {
        strcpy(buffer,
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/html; charset=utf-8\r\n"
            "Connection: close\r\n"
            "\r\n");
    } else {
        strcpy(buffer,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=utf-8\r\n"
            "Connection: close\r\n"
            "\r\n");
    }

    send_net(conn, buffer, strlen(buffer));

    size_t read_size;

    while((read_size=fread(buffer, sizeof(char), BUFSIZ, file)) != 0) {
        send_net(conn, buffer, read_size);
    }

    fclose(file);

}

static HTTPreq _new_req(void) {
    return (HTTPreq) {
        .method = {0},
        .path = {0},
        .proto = {0},
        .state = 0,
        .index = 0,
    };
}

static void _null_req(HTTPreq* req) {
    req->state += 1;
    req->index = 0;
}
