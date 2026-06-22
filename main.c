#include <stdio.h>

#include "http.h"

void fill_handlers(HTTP* http);
void index_page(int conn_descriptor, HTTPreq *http_req);
void about_page(int conn_descriptor, HTTPreq *http_req);
void page_404(int conn_descriptor, HTTPreq *http_req);

int main(void) {
    HTTP* http = new_http("0.0.0.0:80");
    
    if (http==NULL) {
        fprintf(stderr, "ERROR: an HTTP object was not created!");
        return 1;
    }

    fill_handlers(http);

    int8_t listener = listen_http(http);
    
}

void fill_handlers(HTTP* http) {
    handle_http(http, "/", &index_page);
    handle_http(http, "/about", &about_page);
    handle_http(http, "404", &page_404);
}

void index_page(int conn_descriptor, HTTPreq* http_req) {
    parsehtml_http(conn_descriptor, "index/index.html", 200);
}

void about_page(int conn_descriptor, HTTPreq* http_req) {
    parsehtml_http(conn_descriptor, "index/about.html", 200);
} 

void page_404(int conn_descriptor, HTTPreq* http_req) {
    parsehtml_http(conn_descriptor, "index/404.html", 404);
}
