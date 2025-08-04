#include "../include/client_actions.h"
#include "../include/common.h"
#include <string.h>
#include <stdio.h>

#define BUFSZ 1024

// seta o struct info antes do jogo começar
void info_setup(struct info *my_info){
    my_info->start = 0;
    my_info->end = 0;
    for(int i=0; i<100; i++) my_info->move[i] = 0;
}


int client_type(char *msg, struct action *my_action, struct info *my_info){
   
    // jogo terminou so aceita reset e exit 
    int out = 0;
    if(strcmp(msg, "reset") == 0 || strcmp(msg, "exit") == 0) out = 1;

    if(my_info->end == 1 && out != 1){
        logerror("error: the game has ended");
        return 0;
    }

    // começa o jogo
    if(strcmp(msg, "start") == 0){
        my_info->start = 1;
        my_action->type = START;
        return 1;
    }
    
    else{

        // não deixa fazer ação sem começar jogo
        if(my_info->start == 0){
            logerror("error: start the game first");
            return 0;
        }
        
        // captura ação de movimento 
        else if(strcmp(msg, "right") == 0 || strcmp(msg, "left") == 0 
                || strcmp(msg, "up") == 0 || strcmp(msg, "down") == 0){

            my_action->type = MOVE;
            if(strcmp(msg, "up") == 0) my_action->moves[0] = UP;
            else if(strcmp(msg, "right") == 0) my_action->moves[0] = RIGHT; 
            else if(strcmp(msg, "down") == 0) my_action->moves[0] = DOWN;
            else if(strcmp(msg, "left") == 0) my_action->moves[0] = LEFT; 
            
            // ve se o movimento é permitido 
            int ok = 0;
            for(int i=0; i<4; i++){
                if(my_info->move[i] == my_action->moves[0]) ok = 1;
            }
            
            // movimento não permitido
            if(!ok) logerror("error: you can not go this way");
            return ok;

        } 
        
        else if(strcmp(msg, "map") == 0){
            my_action->type = MAP;
            return 1;
        }

        else if(strcmp(msg, "hint") == 0){
            my_action->type = HINT;
            return 1;
        }

        else if(strcmp(msg, "reset") == 0){
            my_action->type = RESET;
            //reseta a info do jogo
            info_setup(my_info);
            my_info->start = 1;
            return 1;
        }

        else if(strcmp(msg, "exit") == 0){
            my_action->type = EXIT;
            return 1;
        }
        
       // digita comando não válido 
        else{
            logerror("error: command not found");
            return 0;
        }
    }
}

void show_movements(struct action *their_action, int ht){

        int cnt = 0;

        // hint ou map
        if(ht) printf("Hint: ");
        else printf("Possible moves: ");

        for(int i=0; i<100; i++){
            // não tem mais movimento
            if(their_action->moves[i] == 0) break;

            if(their_action->moves[i] == UP){
                if(cnt > 0) printf(", "); 
                printf("up"); cnt++;
            }
            else if(their_action->moves[i] == RIGHT){
                if(cnt > 0) printf(", "); 
                printf("right"); cnt++;
            }
            else if(their_action->moves[i] == DOWN){
                if(cnt > 0) printf(", "); 
                printf("down"); cnt++;
            }
            else if(their_action->moves[i] == LEFT){
                if(cnt > 0) printf(", "); 
                printf("left"); cnt++;
            }
        }
        printf(".\n");

}

void show_board(struct action *their_action){

        int size = 0;

        // descobre onde não há mais mapa
        for(int i=0; i<10; i++) 
            if(their_action->board[i][0] < 0 || their_action->board[i][0] > 5){
                size = i;
                break;
            }

        for(int i=0; i<size; i++){
            for(int j=0; j<size; j++){
                if(their_action->board[i][j]==BEGIN) printf(">\t");
                else if(their_action->board[i][j]==PATH) printf("_\t");
                else if(their_action->board[i][j]==WALL) printf("#\t");
                else if(their_action->board[i][j]==CURRENT) printf("+\t");
                else if(their_action->board[i][j]==END) printf("X\t");
                else if(their_action->board[i][j]==HIDDEN) printf("?\t");
            }
            printf("\n");
        }
}

// captura os movimentos validos
void set_move(struct info *my_info, struct action *their_action){
    for(int i=0; i<100; i++) my_info->move[i] = 0;

    int last = 0;
    for(int i=0; i<4; i++){
        if(their_action->moves[i] > 0) 
            my_info->move[last++] = their_action->moves[i];
    }
}

// mostra resposta do servidor
void client_show(struct info *my_info, struct action *their_action, int type){

    if(their_action->type == WIN){
        printf("You escaped!\n");
        show_board(their_action); 
        my_info->end = 1;
    }
    
    // their type = UPDATE ou RESET
    // cliente guarda o que mandou anteriormente para servidor em type
    else{
        if(type == RESET){
            my_info->end = 0;
            show_movements(their_action, 0);
            set_move(my_info, their_action);
        }

        else if(type == START){
            show_movements(their_action, 0);
            set_move(my_info, their_action);
        }

        else if(type == MOVE){
            show_movements(their_action, 0);
            set_move(my_info, their_action);
        }

        else if(type == MAP){
           show_board(their_action); 
        }

        else if(type == HINT){
            show_movements(their_action, 1);
        }
    }

}
