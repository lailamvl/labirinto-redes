#include "../include/common.h"
#include "../include/server_actions.h"

#include <asm-generic/socket.h>
#include <complex.h>
#include <stdlib.h>
#include <stdio.h>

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

    if(argc < 5){
        usage(argc, argv);
    }
    
    // le o tabuleiro do input    
    struct game my_game; 
    read_board(argv[4], &my_game);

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

    //printf("bound to to %s\n, waiting connections", addrstr);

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
        printf("client connected\n");

        while(1){
            
            // recebe mensagem do cliente 
            struct action their_action;            
            size_t count = recv(csock, &their_action, sizeof(their_action), 0);

            if(their_action.type == EXIT){
                printf("client disconnected \n");
                break;
            }

            struct action my_action; 
            action_setup(&my_action);

            server_action(&my_game, &their_action, &my_action);
            count = send(csock, &my_action, sizeof(my_action), 0);
            if(count != sizeof(my_action)){
                logexit("send");
            }
        }
        close(csock);
    }


    exit(EXIT_SUCCESS);
}

