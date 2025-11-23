#pragma once

#include "util.h"

namespace Bitboards {
    extern Bitboard knightAttacks[64];
    extern Bitboard kingAttacks[64];
    extern Bitboard pawnAttacksWhite[64];
    extern Bitboard pawnAttacksBlack[64];
    
    void init();
    
    Bitboard bishopAttacks(Square sq, Bitboard occ);
    Bitboard rookAttacks(Square sq, Bitboard occ);
    Bitboard queenAttacks(Square sq, Bitboard occ);
    
    Bitboard attacksTo(Square sq, Bitboard occ, const Position& pos);
    bool isSquareAttacked(Square sq, Color attackerColor, Bitboard occ, const Position& pos);
}
