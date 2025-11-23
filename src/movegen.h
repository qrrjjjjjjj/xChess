#pragma once

#include "util.h"
#include <vector>

std::vector<Move> generateLegalMoves(Position& pos);
std::vector<Move> generateCaptures(Position& pos);
bool isInCheck(const Position& pos, Color side);
void makeMove(Position& pos, const Move& m);
void unmakeMove(Position& pos, const Move& m);

struct UndoInfo {
    int castlingRights;
    Square enPassantSquare;
    int halfmoveClock;
    uint64_t zobristKey;
    PieceType captured;
};
