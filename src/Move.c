#include "Move.h"
#include "MoveGenerator.h"
#include "ChessBoard.h"

void moveToText(char* moveStr, uint16_t move)
{
    int fromSq = getFromSq(move);
    int toSq   = getToSq(move);

    moveStr[0] = 'a' + (fromSq % 8);
    moveStr[1] = '1' + (fromSq / 8);

    moveStr[2] = 'a' + (toSq % 8);
    moveStr[3] = '1' + (toSq / 8);

    if (getPromotionPiece(move))
    {
        switch (getPromotionPiece(move))
        {
            case queenPromotion:
                moveStr[4] = 'q';
                break;

            case rookPromotion:
                moveStr[4] = 'r';
                break;

            case bishopPromotion:
                moveStr[4] = 'b';
                break;

            case knightPromotion:
                moveStr[4] = 'n';
                break;

            default:
                moveStr[4] = 'q';
                break;
        }

        moveStr[5] = '\0';
    }
    else
    {
        moveStr[4] = '\0';
    }
}

uint16_t textToMove(char* moveTxt, ChessBoard* chessBoard, AttackTables* attackTables)
{
    uint8_t promotionPiece = 0;

    uint8_t fromFile = moveTxt[0] - 'a';
    uint8_t fromRank = moveTxt[1] - '1';

    uint8_t toFile = moveTxt[2] - 'a';
    uint8_t toRank = moveTxt[3] - '1';

    uint8_t fromSq = fromRank * 8 + fromFile;
    uint8_t toSq = toRank * 8 + toFile;

    uint64_t fromBitboard = 1ULL << fromSq;
    uint64_t toBitboard = 1ULL << toSq;

    uint8_t piece = chessBoard->pieceLookup[fromSq];

    char promotion = moveTxt[4];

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

    return playedMove;
}