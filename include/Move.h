#pragma once

#include <stdint.h>
#include "Utils.h"

typedef struct ChessBoard ChessBoard;
typedef struct AttackTables AttackTables;


#define EMPTY_PROMOTION_FLAG 0
#define EMPTY_ENPASSANT_FLAG 0

#define ENPASSANT_PRESENT_FLAG 1

typedef struct MoveList
{
    uint16_t* moves;
    int nextIndex;
}MoveList;

typedef struct MoveScore
{
    int16_t eval;
    uint16_t move;
}MoveScore;

enum PromotionPieces
{
    queenPromotion = 1,
    rookPromotion = 2,
    bishopPromotion = 3,
    knightPromotion = 4,
    numOfPromotionPieces = 5
};

enum MovePosition
{
    fromPosition = 0,
    toPosition = 6,
    promotionPosition = 12,
    enPassantPosition = 15,
};

enum MoveMasks
{
    fromMask      = 0b0000000000111111,
    toMask        = 0b0000111111000000,
    promotionMask = 0b0111000000000000,
    enPassantMask = 0b1000000000000000,
};

static const uint8_t promotionFlagToPiece[5] =
{
    [0]               = whitePawn,
    [knightPromotion] = whiteKnight,
    [bishopPromotion] = whiteBishop,
    [rookPromotion]   = whiteRook,
    [queenPromotion]  = whiteQueen
};

static inline uint8_t getPromotionPiece(uint16_t move)
{
    return (move & promotionMask) >> promotionPosition;
}

static inline uint8_t getFromSq(uint16_t move)
{
    return (move & fromMask) >> fromPosition;
}

static inline uint8_t getToSq(uint16_t move)
{
    return (move & toMask) >> toPosition;
}

static inline uint64_t getFromBitboard(uint16_t move)
{
    return 1ULL << ((move & fromMask) >> fromPosition);
}

static inline uint64_t getToBitboard(uint16_t move)
{
    return 1ULL << ((move & toMask) >> toPosition);
}

static inline uint8_t isTacticalMove(uint8_t capturedPiece, uint16_t move)
{    
    return (capturedPiece != empty) || getPromotionPiece(move) || move & enPassantMask;
}

static inline uint16_t constructMove(uint64_t from, uint64_t to, uint16_t promotionFlag, uint16_t enPassantFlag)
{
    uint16_t move = 0;
    move |= getSqInd(from) << fromPosition;
    move |= getSqInd(to) << toPosition;
    move |= promotionFlag << promotionPosition;
    move |= enPassantFlag << enPassantPosition;

    return move; 
}

void moveToText(char* moveStr, uint16_t move);
uint16_t textToMove(char* moveTxt, ChessBoard* chessBoard, AttackTables* attackTables);