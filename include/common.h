#ifndef COMMON_H
#define COMMON_H

#include <stdlib.h>
#include <arpa/inet.h>

#define START 0
#define MOVE 1
#define MAP 2
#define HINT 3
#define UPDATE 4
#define WIN 5
#define RESET 6
#define EXIT 7

#define UP 1
#define RIGHT 2
#define DOWN 3
#define LEFT 4

#define WALL 0
#define PATH 1
#define BEGIN 2
#define END 3
#define HIDDEN 4
#define CURRENT 5

struct action{
    int type;
    int moves[100];
    int board[10][10];
};


void action_setup(struct action *my_action);

void logerror(const char *msg);

void logexit(const char *msg);

int addrparse(const char *addrstr, const char *portstr,
        struct sockaddr_storage *storage);

void addrtostr(const struct sockaddr *addr, char *str, size_t strsize);

int server_sockaddr_init(const char *proto, const char *portstr,
                        struct sockaddr_storage *storage);

#endif
