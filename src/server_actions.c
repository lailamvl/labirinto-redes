#include "../include/server_actions.h"
#include "../include/common.h"
#include <string.h>
#include <stdio.h>

#define BUFSZ 1024

// le input
void read_board(const char *arch_path, struct game *my_game){
    FILE *arch = fopen(arch_path, "r");

    if(arch == NULL){
        logexit("file");
    }
    
    char line[BUFSZ];
    int line_sz = 0;

    // descobre quantas linhas tem
    while(fgets(line, sizeof(line), arch)){
        line_sz++;     
    }
    rewind(arch);
    
    my_game->size = line_sz;

    for(int i=0; i<line_sz; i++){
        for(int j=0; j<line_sz; j++){
            fscanf(arch, "%d", &(my_game->board[i][j]));
            if(my_game->board[i][j] == BEGIN){
                my_game->posi = i;
                my_game->posj = j;
            }
            else if(my_game->board[i][j] == END){
                my_game->endi = i;
                my_game->endj = j;
            }
        }
    }

    for(int i=0; i<line_sz; i++)
        for(int j=0; j<line_sz; j++) my_game->visited[i][j] = 0;

    update_position(my_game, my_game->posi, my_game->posj); 
     
}

// movimentos em sentido horario UP RIGHT DOWN LEFT
int mov[4][2] = {{-1,0}, {0,1}, {1,0}, {0,-1}};
int diag[4][2] ={{-1,-1}, {-1,1}, {1,-1}, {1,1}};

int possible_mov(int cordx, int cordy, int size){
    return (cordx >= 0 && cordx < size &&
            cordy >= 0 && cordy < size);
}

// descobre onde pode se mover
void movements(struct game *my_game, int *moves){

    int posi = my_game->posi;
    int posj = my_game->posj;
    int size = my_game->size;
    
    int last = 0;
    for(int i=0; i<4; i++){
        int x = mov[i][0];
        int y = mov[i][1];
        if(possible_mov(posi + x, posj + y, size) && 
            my_game->board[posi + x][posj + y] != WALL){
            moves[last++] = i+1;
        }
    }

} 

// faz update na posição apos se mover
void update_position(struct game* my_game, int newposi, int newposj){
    if(possible_mov(newposi, newposj, my_game->size) && 
            my_game->board[newposi][newposj] != WALL){
        my_game->visited[newposi][newposj] = 1;
        my_game->posi = newposi;
        my_game->posj = newposj;

        for(int i=0; i<4; i++){
            my_game->visited[newposi + mov[i][0]][newposj + mov[i][1]] = 1;
        }
        for(int i=0; i<4; i++){
            my_game->visited[newposi + diag[i][0]][newposj + diag[i][1]] = 1;
        }
    }
}

// realiza dfs para dica
int vis[10][10];
int bef[10][10];
void dfs(int posi, int posj, struct game *my_game){

    vis[posi][posj] = 1; 
    for(int i=0; i<4; i++){

        int newposi = posi + mov[i][0];
        int newposj = posj + mov[i][1]; 

        if(possible_mov(newposi, newposj, my_game->size) &&
            my_game->board[newposi][newposj] != WALL && 
            !vis[newposi][newposj]){
            
            bef[newposi][newposj] = (i+2)%4;
            dfs(newposi, newposj, my_game);
        }
    }
}

// realiza ação conforme tipo do cliente
void server_action(struct game *my_game, struct action *their_action, struct action *my_action){
    int type = their_action->type;

    if(type == START){
        movements(my_game, my_action->moves);
        my_action->type = UPDATE;

        printf("starting a new game\n");
    }

    else if(type == MOVE){

        int posi = my_game->posi, posj = my_game->posj;
        int mov_type = their_action->moves[0];


        if(mov_type == 0) logerror("did not move");

        int newposi = posi + mov[mov_type - 1][0];
        int newposj = posj + mov[mov_type - 1][1];
        
        // atualiza o board
        update_position(my_game,newposi,newposj);

        // atualiza o movimento e o type da ação 
        movements(my_game, my_action->moves);
        
        // se o movimento ganha o jogo
        if(my_game->board[newposi][newposj] == END){
            my_action->type = WIN;
            for(int i=0; i<my_game->size; i++){
                for(int j=0; j<my_game->size; j++){
                    my_action->board[i][j] = my_game->board[i][j];
                }
            }
        }

        else my_action->type = UPDATE; 
        
    }

    else if(type == MAP){
        int size = my_game->size;
        
        // manda as posições ja vistas
        for(int i=0; i<size; i++){
            for(int j=0; j<size; j++){
                int num = my_game->board[i][j];
                if(my_game->visited[i][j]){
                    my_action->board[i][j] = num;
                }
                else my_action->board[i][j] = HIDDEN;
            }
        }
        
        // manda a posição atual e o raio a partir dela
        my_action->board[my_game->posi][my_game->posj] = CURRENT;        
        my_action->type = UPDATE;
    }

    else if(type == HINT){
        for(int i=0; i<10; i++){
            for(int j=0; j<10; j++){
                bef[i][j] = -1;
                vis[i][j] = 0;
            }
        }
        dfs(my_game->posi, my_game->posj, my_game); 

        int aux[100];
        for(int i=0; i<100; i++) aux[i] = -1;

        int idx = 0;
        int posi = my_game->endi, posj = my_game->endj;

        while(bef[posi][posj] != -1){
             int mv = bef[posi][posj];
             aux[idx++] = mv;
             posi = posi + mov[mv][0];
             posj = posj + mov[mv][1];
        }
        
        int last = 100;
        for(int i=0; i<100; i++) if(aux[i] == -1){
            last = i;
            break;
        }
        
        for(int i=0; i<last; i++){
            my_action->moves[last-1-i] = (aux[i] + 2)%4+ 1;
        }

        my_action->type = UPDATE;
    }
    
    else if(type == RESET){
        int size = my_game->size;

        for(int i=0; i<size; i++){
           for(int j=0; j<size; j++){
               if(my_game->board[i][j] == BEGIN){
                  my_game->posi = i;
                  my_game->posj = j;
               }
               my_game->visited[i][j] = 0;
            }
        }
        movements(my_game, my_action->moves);
        update_position(my_game, my_game->posi, my_game->posj);

        my_action->type = UPDATE;
        printf("starting a new game\n");
    }
}
