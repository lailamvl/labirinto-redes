#include "common.h"

#include <asm-generic/socket.h>
#include <complex.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>

void usage(int argc, char **argv){
    printf("usage: %s <v4|v6> <server port>", argv[0]);
    printf("example: %s 51511\n", argv[0]);
    exit(EXIT_FAILURE);
} 

#define BUFSZ 1024

int main(int argc, char **argv){
    if(argc < 3){
        usage(argc, argv);
    }
    
    struct sockaddr_storage storage;
    if(server_sockaddr_init(argv[1], argv[2], &storage) != 0){
        usage(argc, argv);
    }

    int s = socket(storage.ss_family, SOCK_STREAM, 0);
    if(s == -1){
        logexit("socket");
    }

    int enable = 1;
    if(setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(int)) != 0){
        logexit("setsockopt(SO_REUSEADDR) error");
    }

    struct sockaddr *addr = (struct sockaddr *)(&storage);
    if(bind(s, addr, sizeof(storage)) != 0) {
        logexit("connect");
    }

    if(listen(s, 10) != 0){
        logexit("listen");
    }

    char addrstr[BUFSZ];
    addrtostr(addr, addrstr, BUFSZ);

    printf("bound to to %s\n, waiting connections", addrstr);

    while(1){
        struct sockaddr_storage cstorage;
        struct sockaddr *caddr = (struct sockaddr *) (&cstorage);

        socklen_t caddrlen = sizeof(cstorage);

        int csock = accept(s, caddr, &caddrlen);
        if(csock == -1){
            logexit("accept");
        }

        char caddrstr[BUFSZ];
        addrtostr(caddr, caddrstr, BUFSZ);
        printf("[log] connection from %s\n", caddrstr);


        while(1){
            char buf[BUFSZ];
            memset(buf, 0, BUFSZ);

            size_t count = recv(csock, buf, BUFSZ - 1, 0);
            if(count == 0){
                break;
            }
            printf("[msg] %s, %d bytes : %s\n", caddrstr, (int) count, buf);

            //sprintf(buf,  "remote endpoint: %.1000s\n", caddrstr);


            char buf2[BUFSZ];
            sprintf(buf2, "recebi do client msg = %.100s", buf);
            count = send(csock, buf2, strlen(buf2) + 1, 0);
            if(count != strlen(buf2) + 1){
                logexit("send");
            }
        }
        close(csock);
    }


    exit(EXIT_SUCCESS);
}

