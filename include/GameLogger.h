#pragma once

#include <stdint.h>

typedef struct GameLog{
    int nextMoveIndex;
    uint16_t moves[1024];
    int nodesSearched[1024];
    int eval[1024];
}GameLog;

void writeLog();
void addMoveToLog(uint16_t move, int eval, int nodesSearched);
void initGameLog();
int getPreviusEval();