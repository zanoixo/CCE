#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "ChessBoard.h"
#include "Search.h"
#include "Utils.h"
#include "Tests.h"
#include "TranspositionTables.h"
#include "ChessClock.h"
#include "MakeMove.h"
#include "AttackTables.h"
#include "MoveGenerator.h"
#include "MoveGrader.h"
#include "Eval.h"
#include "GameLogger.h"

#define MAX_LINE 2048

uint16_t userMove(char* from, char* to, char promotion, ChessBoard* chessBoard, AttackTables* attackTables, TranspositionTableHashes* hashes)
{
    uint8_t promotionPiece = 0;

    uint8_t fromFile = from[0] - 'a';
    uint8_t fromRank = from[1] - '1';

    uint8_t toFile = to[0] - 'a';
    uint8_t toRank = to[1] - '1';

    uint8_t fromSq = fromRank * 8 + fromFile;
    uint8_t toSq = toRank * 8 + toFile;

    uint64_t fromBitboard = 1ULL << fromSq;
    uint64_t toBitboard = 1ULL << toSq;

    uint8_t piece = chessBoard->pieceLookup[fromSq];

    switch (promotion)
    {
        case 'q':
            promotionPiece |= queenPromotion;
            break;
        case 'r':
            promotionPiece |= rookPromotion;
            break;
        case 'n':
            promotionPiece |= knightPromotion;
            break;
        case 'b':
            promotionPiece |= bishopPromotion;
            break;
        default:
            break;
    }

    MoveList moveList;
    uint16_t moves[MAX_MOVE_COUNT];
    moveList.moves = moves;
    moveList.nextIndex = 0;

    uint16_t playedMove = 0;

    switch (piece)
    {
        case whitePawn:
        case blackPawn:
            generatePawnMoves(chessBoard, attackTables, &moveList);
            break;
        case whiteKnight:
        case blackKnight:
            generateKnightMoves(chessBoard, attackTables, &moveList);
            break;
        case whiteBishop:
        case blackBishop:
            generateBishopMoves(chessBoard, attackTables, &moveList);
            break;
        case whiteRook:
        case blackRook:
            generateRookMoves(chessBoard, attackTables, &moveList);
            break;
        case whiteQueen:
        case blackQueen:
            generateQueenMoves(chessBoard, attackTables, &moveList);
            break;
        case whiteKing:
        case blackKing:
        {
            generateKingMoves(chessBoard, attackTables, &moveList);
            generateCastleMoves(chessBoard, attackTables, &moveList);
            break;
        }
    }

    for (int i = 0; i < moveList.nextIndex; i++)
    {
        if (fromBitboard == getFromBitboard(moveList.moves[i]) && toBitboard == getToBitboard(moveList.moves[i]) && promotionPiece == getPromotionPiece(moveList.moves[i]))
        {
            playedMove = moveList.moves[i];
            break;
        }   
    }

    makeMove(chessBoard, playedMove, hashes);

    return playedMove;
}

void bestMove(char* moveStr, ChessBoard *ChessBoard, AttackTables *attackTables, TranspositionTableHashes* hashes, TranspositionTable* transpositionTable, uint64_t timePerMove)
{
    
    MoveScore best = evaluate(ChessBoard, attackTables, hashes, transpositionTable, timePerMove);

    moveToText(moveStr, best.move);

    int mateInNumberOfMoves = 0;

    if (best.eval > MATED_TRESHOLD)
    {
        mateInNumberOfMoves = -(MATED + best.eval);
    }

    if (best.eval < -MATED_TRESHOLD)
    {
        mateInNumberOfMoves = -(MATED - best.eval);
    }
    
    if (mateInNumberOfMoves != 0)
    {
        printf("move: %s Mate in %d, evla %d\n", moveStr, mateInNumberOfMoves, best.eval);
    }
    else
    {
        double score = best.eval / 100.0;
        printf("move: %s evaluated at %.2f\n", moveStr, score);
    }
        
}

void applyUCIMoves(char *moves, ChessBoard *chessBoard, AttackTables *attackTables, TranspositionTableHashes* hashes)
{
    char *token = strtok(moves, " ");

    char from[1024][3];
    char to[1024][3];
    char promotion[1024];

    int count = 0;

    while (token)
    {
        if (strlen(token) >= 4)
        {
            from[count][0] = token[0];
            from[count][1] = token[1];
            from[count][2] = '\0';

            to[count][0] = token[2];
            to[count][1] = token[3];
            to[count][2] = '\0';

            promotion[count] = 0;

            if (strlen(token) == 5)
                promotion[count] = token[4];

            count++;
        }

        token = strtok(NULL, " ");
    }

    for (int i = 0; i < count; i++)
    {
        incrementAge();
        uint16_t move = userMove(from[i], to[i], promotion[i], chessBoard, attackTables, hashes);

        if (i == count - 1)
            addMoveToLog(move, 0, -1);
    }
}

void uci_loop()
{
    char line[MAX_LINE];
    uint64_t timePerMove = 10000;
    //runAllTests();
    ChessBoard* chessBoard = initChessBoard();
    AttackTables* attackTables = initAttackTables();
    TranspositionTableHashes* hashes = initTranpositionTableHashes();
    TranspositionTable* transpositionTable = initTranpositionTable();
    initPassedPawnMasks();
    initIsolatedPawnMasks();
    initCaptureScores();

    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);

    while (fgets(line, sizeof(line), stdin))
    {
        line[strcspn(line, "\n")] = 0;

        if (strcmp(line, "uci") == 0)
        {
            printf("id name CCE\n");
            printf("id author Zan Hribar\n");
            printf("uciok\n");
            fflush(stdout);
        }

        else if (strcmp(line, "isready") == 0)
        {
            printf("readyok\n");
            fflush(stdout);
        }

        else if (strcmp(line, "ucinewgame") == 0)
        {
            clearHistoryHeuristic();
            clearTranspositionTable(transpositionTable);
            initGameLog();
        }

        else if (strncmp(line, "position startpos", 17) == 0) 
        { 
            initStartingPosition(chessBoard, hashes);
            initAge();
            char *moves = strstr(line, "moves"); 
            if (moves)
            { 
                moves += 6; 
                applyUCIMoves(moves, chessBoard, attackTables, hashes); 
            } 
        } 

        else if (strncmp(line, "go", 2) == 0) 
        { 
            ChessClock clock;
            ParseTime(line, &clock);

            timePerMove = CalculateTime(&clock, isBlack(chessBoard), getCurrentAge());

            char moveStr[6];
            bestMove(moveStr, chessBoard, attackTables, hashes, transpositionTable, timePerMove);
            printf("bestmove %s\n", moveStr);
            fflush(stdout); 
        }

        else if (strcmp(line, "quit") == 0)
        {
            break;
        }
    }

    free(transpositionTable);
    free(chessBoard);
    free(attackTables);
}

int main() {
    uci_loop();
    return 0;
}