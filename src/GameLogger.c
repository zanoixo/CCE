#include <stdio.h>
#include <time.h>

#include "GameLogger.h"
#include "Move.h"

GameLog gameLog;

void initGameLog()
{
    gameLog.nextMoveIndex = 0;
}

void writeLog()
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    char filename[64];

    strftime(filename, sizeof(filename),"logs/gameLog_%Y-%m-%d_%H-%M-%S.txt", t);

    FILE *file = fopen(filename, "w");

    if (file == NULL)
        return;

    for (int moveInd = 0; moveInd < gameLog.nextMoveIndex; moveInd++)
    {
        char moveTxt[6];
        moveToText(moveTxt, gameLog.moves[moveInd]);

        fprintf(file, "%s %d ", moveTxt, gameLog.nodesSearched[moveInd]);
    }

    fclose(file);
}

int getPreviusEval()
{
    int prevIndex = gameLog.nextMoveIndex - 3;

    if (prevIndex < 0)
        return 0;

    return gameLog.eval[prevIndex];
    
}

void addMoveToLog(uint16_t move, int eval, int nodesSearched)
{
    gameLog.moves[gameLog.nextMoveIndex] = move;
    gameLog.eval[gameLog.nextMoveIndex] = eval;
    gameLog.nodesSearched[gameLog.nextMoveIndex] = nodesSearched;
    gameLog.nextMoveIndex++;
}