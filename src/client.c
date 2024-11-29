#include "../include/common.h"
#include "../include/client_actions.h"

#include <complex.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>

void usage(int argc, char **argv){
    printf("usage: %s <server IP> <server port>", argv[0]);
    printf("example: %s 127.0.0.1 5151", argv[0]);
    exit(EXIT_FAILURE);
} 

#define BUFSZ 1024

int main(int argc, char **argv){
    if(argc < 3){
        usage(argc, argv);
    }
    
    struct sockaddr_storage storage;
    if(addrparse(argv[1], argv[2], &storage) != 0){
        usage(argc, argv);
    }

    int s = socket(storage.ss_family, SOCK_STREAM, 0);
    if(s == -1){
        logexit("socket");
    }

    struct sockaddr *addr = (struct sockaddr *)(&storage);
    if(connect(s, addr, sizeof(storage)) !=0) {
        logexit("connect");
    }

    char addrstr[BUFSZ];
    addrtostr(addr, addrstr, BUFSZ);

   
    // guarda alguns estados do jogo 
    struct info my_info;
    info_setup(&my_info);

    while(1){
        // mensagem escrita 
        char buf[BUFSZ];
        memset(buf, 0,  BUFSZ);
        
        struct action my_action;
        while(1){
            printf("> ");
            fgets(buf, BUFSZ-1, stdin);
            buf[strlen(buf)-1] = '\0';

            // estrutura da mensagem
            action_setup(&my_action);
            int ok = client_type(buf, &my_action, &my_info);
            if(ok) break; 
        }

        int type = my_action.type;

        // envia mensagem
        size_t count = send(s, &my_action, sizeof(my_action), 0);
        if(type == EXIT){
            break;
        }
       
        // recebe mensagem 
        struct action their_action; 
        count = recv(s, &their_action, sizeof(their_action), 0);


        if(count != sizeof(their_action)) break;
        
        // mostra resposta
        client_show(&my_info, &their_action, type);
    }
    close(s);


    exit(EXIT_SUCCESS);
}

