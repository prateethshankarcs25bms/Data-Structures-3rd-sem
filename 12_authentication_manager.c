#include <stdlib.h>
#include <string.h>
#define MAX_TOKENS 2000

typedef struct {
    char id[6];
    int expiry;
} Token;

typedef struct {
    int ttl, size;
    Token tokens[MAX_TOKENS];
} AuthenticationManager;

AuthenticationManager* authenticationManagerCreate(int timeToLive)
{
    AuthenticationManager *m = calloc(1, sizeof *m);
    m->ttl = timeToLive;
    return m;
}

void authenticationManagerGenerate(AuthenticationManager* obj, char* tokenId, int currentTime)
{
    Token *t = &obj->tokens[obj->size++];
    strcpy(t->id, tokenId);
    t->expiry = currentTime + obj->ttl;
}

void authenticationManagerRenew(AuthenticationManager* obj, char* tokenId, int currentTime)
{
    for (int i = 0; i < obj->size; i++) {
        Token *t = &obj->tokens[i];
        if (strcmp(t->id, tokenId) == 0) {
            if (t->expiry > currentTime)
                t->expiry = currentTime + obj->ttl;
            return;
        }
    }
}

int authenticationManagerCountUnexpiredTokens(AuthenticationManager* obj, int currentTime)
{
    int alive = 0;
    for (int i = 0; i < obj->size; i++)
        alive += obj->tokens[i].expiry > currentTime;
    return alive;
}

void authenticationManagerFree(AuthenticationManager* obj)
{
    free(obj);
}
