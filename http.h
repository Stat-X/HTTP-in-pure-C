#ifndef EXTCLIB_HTTP_H_
#define EXTCLIB_HTTP_H_

#include <stdint.h>
#include "HashTable\functions_hash_table.h"

#define METHOD_SIZE 16
#define PATH_SIZE   2048
#define PROTO_SIZE  16

typedef struct HTTPreq {
    char method[METHOD_SIZE];
    char path[PATH_SIZE];
    char proto[PROTO_SIZE];
    uint8_t state;
    size_t index;
} HTTPreq; 


typedef struct HTTP {
    const char* host;
    size_t len;
    size_t cap;
    void(**funcs)(int, HTTPreq*);
    HashTable* ht;  
} HTTP;



extern HTTP *new_http(const char *adress);
extern void free_http(HTTP *http);
extern int8_t listen_http(HTTP *http);
extern void handle_http(HTTP *http, char *path, void(*)(int, HTTPreq*));
extern void parsehtml_http(int conn, char *filename, int status_code);

#endif
