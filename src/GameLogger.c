#include <stdio.h>
#include <time.h>

#include "GameLogger.h"
#include "Move.h"
#include "TranspositionTables.h"
#include "ChessBoard.h"
#include "MakeMove.h"
#include "Search.h"

GameLog gameLog;
int maxNodes = -1;
int loggingEnabled = 1;

int isLoggingEnables()
{
    return loggingEnabled;
}

void enableLogging()
{
    loggingEnabled = 1;
}

void disableLogging()
{
    loggingEnabled = 0;
}

int getMaxNodes()
{
    return maxNodes;
}

void initGameLog()
{
    gameLog.nextMoveIndex = 0;
}

void writeLog()
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    char filename[64];

    strftime(filename, sizeof(filename),"logs/gameLog_%Y-%m-%d_%H-%M-%S.log", t);

    FILE *file = fopen(filename, "w");

    if (file == NULL)
        return;

    for (int moveInd = 0; moveInd < gameLog.nextMoveIndex; moveInd++)
    {
        char moveTxt[6];
        moveToText(moveTxt, gameLog.moves[moveInd]);

        fprintf(file, "%s %d %d ", moveTxt, gameLog.nodesSearched[moveInd], gameLog.eval[moveInd]);
    }

    fclose(file);
}

void readLog(char* filename, ChessBoard* chessBoard, AttackTables* attackTables, TranspositionTableHashes* hashes)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
        return;

    gameLog.nextMoveIndex = 0;

    char moveTxt[6];
    int nodesSearched;
    int eval;

    while (fscanf(file, "%5s %d %d", moveTxt, &nodesSearched, &eval) == 3)
    {
        int moveInd = gameLog.nextMoveIndex;

        uint16_t move = textToMove(moveTxt, chessBoard, attackTables);

        gameLog.moves[moveInd] = move;
        gameLog.nodesSearched[moveInd] = nodesSearched;
        gameLog.eval[moveInd] = eval;

        gameLog.nextMoveIndex++;

        makeMove(chessBoard, move, hashes);
    }

    fclose(file);
}

void loadGameFromlog(char* filename, ChessBoard* chessBoard, AttackTables* attackTables, TranspositionTableHashes* hashes, TranspositionTable* transpositionTable)
{
    disableLogging();

    clearHistoryHeuristic();
    clearTranspositionTable(transpositionTable);
    initStartingPosition(chessBoard, hashes);

    initGameLog();
    readLog(filename, chessBoard, attackTables, hashes);

    int startInd;

    if (gameLog.nodesSearched[0] == -1)
        startInd = 1;
    else
        startInd = 0;

    uint64_t timePerMove = 3600000;

    for(int searchMoveInd = startInd; searchMoveInd < gameLog.nextMoveIndex; searchMoveInd += 2)
    {
        initStartingPosition(chessBoard, hashes);
        initAge();
        maxNodes = gameLog.nodesSearched[searchMoveInd];

        for (int playedMoveInd = 0; playedMoveInd < searchMoveInd; playedMoveInd++)
        {
            incrementAge();
            makeMove(chessBoard, gameLog.moves[playedMoveInd], hashes);
        }

        MoveScore moveFound = evaluate(chessBoard, attackTables, hashes, transpositionTable, timePerMove);

        char moveTxt[6];

        moveToText(moveTxt, moveFound.move);

        int mateInNumberOfMoves = 0;

        if (moveFound.eval > MATED_TRESHOLD)
        {
            mateInNumberOfMoves = -(MATED + moveFound.eval);
        }

        if (moveFound.eval < -MATED_TRESHOLD)
        {
            mateInNumberOfMoves = -(MATED - moveFound.eval);
        }
        
        if (mateInNumberOfMoves != 0)
        {
            printf("move: %s Mate in %d, evla %d\n", moveTxt, mateInNumberOfMoves, moveFound.eval);
        }
        else
        {
            double score = moveFound.eval / 100.0;
            printf("move: %s evaluated at %.2f\n", moveTxt, score);
        }

        //if (moveFound.move != gameLog.moves[searchMoveInd])
        //{
        //    printf("LOG NOT READ CORRECTLY %d, %d\n", moveFound.move, gameLog.moves[searchMoveInd]);
        //    exit(1);
        //}
    }

    enableLogging();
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