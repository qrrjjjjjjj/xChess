#pragma once

#include "util.h"

namespace Zobrist {
    extern uint64_t piece[12][64];
    extern uint64_t castling[16];
    extern uint64_t enPassant[8];
    extern uint64_t sideToMove;
    
    void init();
    uint64_t computeKey(const Position& pos);
}
