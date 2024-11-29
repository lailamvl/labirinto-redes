#ifndef CLIENT_ACTIONS_H
#define CLIENT_ACTIONS_H

#include "common.h"

struct info{
    int start;
    int end;
    int move[100];
};

void info_setup(struct info *my_info);
// Transforma uma mensagem digitada no struct action
int client_type(char *msg, struct action *my_action, struct info *my_info);

// Recebe a mensagem do server e mostra na tela
void client_show(struct info *my_info, struct action *their_action, int type);

#endif
