#pragma once

#include <stdint.h>

typedef struct ChessBoard ChessBoard;
typedef struct AttackTables AttackTables;
typedef struct TranspositionTable TranspositionTable;
typedef struct TranspositionTableHashes TranspositionTableHashes;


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
int getMaxNodes();
void loadGameFromlog(char* filename, ChessBoard* chessBoard, AttackTables* attackTables, TranspositionTableHashes* hashes, TranspositionTable* transpositionTable);
int isLoggingEnables();
void enableLogging();
void disableLogging();