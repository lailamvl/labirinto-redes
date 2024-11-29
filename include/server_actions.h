#ifndef SERVER_ACTIONS_H
#define SERVER_ACTIONS_H

#include "common.h"

struct game{
    int board[10][10];
    int visited[10][10];
    int size;
    int posi;
    int posj;
    int endi;
    int endj;
};

// Le o tabuleiro do arquivo
void read_board(const char* arch_path, struct game *my_game);

void server_action(struct game *my_game,struct action *their_action, struct action *my_action);

void movements(struct game *my_game, int *moves);

void update_position(struct game *my_game, int newposi, int newposj);

#endif
