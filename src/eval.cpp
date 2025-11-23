#include "eval.h"
#include "bitboard.h"

constexpr int pstPawn[64] = {
      0,   0,   0,   0,   0,   0,   0,   0,
     50,  50,  50,  50,  50,  50,  50,  50,
     10,  10,  20,  30,  30,  20,  10,  10,
      5,   5,  10,  25,  25,  10,   5,   5,
      0,   0,   0,  20,  20,   0,   0,   0,
      5,  -5, -10,   0,   0, -10,  -5,   5,
      5,  10,  10, -20, -20,  10,  10,   5,
      0,   0,   0,   0,   0,   0,   0,   0
};

constexpr int pstKnight[64] = {
    -50, -40, -30, -30, -30, -30, -40, -50,
    -40, -20,   0,   0,   0,   0, -20, -40,
    -30,   0,  10,  15,  15,  10,   0, -30,
    -30,   5,  15,  20,  20,  15,   5, -30,
    -30,   0,  15,  20,  20,  15,   0, -30,
    -30,   5,  10,  15,  15,  10,   5, -30,
    -40, -20,   0,   5,   5,   0, -20, -40,
    -50, -40, -30, -30, -30, -30, -40, -50
};

constexpr int pstBishop[64] = {
    -20, -10, -10, -10, -10, -10, -10, -20,
    -10,   0,   0,   0,   0,   0,   0, -10,
    -10,   0,   5,  10,  10,   5,   0, -10,
    -10,   5,   5,  10,  10,   5,   5, -10,
    -10,   0,  10,  10,  10,  10,   0, -10,
    -10,  10,  10,  10,  10,  10,  10, -10,
    -10,   5,   0,   0,   0,   0,   5, -10,
    -20, -10, -10, -10, -10, -10, -10, -20
};

constexpr int pstRook[64] = {
      0,   0,   0,   0,   0,   0,   0,   0,
      5,  10,  10,  10,  10,  10,  10,   5,
     -5,   0,   0,   0,   0,   0,   0,  -5,
     -5,   0,   0,   0,   0,   0,   0,  -5,
     -5,   0,   0,   0,   0,   0,   0,  -5,
     -5,   0,   0,   0,   0,   0,   0,  -5,
     -5,   0,   0,   0,   0,   0,   0,  -5,
      0,   0,   0,   5,   5,   0,   0,   0
};

constexpr int pstQueen[64] = {
    -20, -10, -10,  -5,  -5, -10, -10, -20,
    -10,   0,   0,   0,   0,   0,   0, -10,
    -10,   0,   5,   5,   5,   5,   0, -10,
     -5,   0,   5,   5,   5,   5,   0,  -5,
      0,   0,   5,   5,   5,   5,   0,  -5,
    -10,   5,   5,   5,   5,   5,   0, -10,
    -10,   0,   5,   0,   0,   0,   0, -10,
    -20, -10, -10,  -5,  -5, -10, -10, -20
};

constexpr int pstKing[64] = {
    -30, -40, -40, -50, -50, -40, -40, -30,
    -30, -40, -40, -50, -50, -40, -40, -30,
    -30, -40, -40, -50, -50, -40, -40, -30,
    -30, -40, -40, -50, -50, -40, -40, -30,
    -20, -30, -30, -40, -40, -30, -30, -20,
    -10, -20, -20, -20, -20, -20, -20, -10,
     20,  20,   0,   0,   0,   0,  20,  20,
     20,  30,  10,   0,   0,  10,  30,  20
};

int getPst(PieceType pt, Square sq, Color c) {
    if (c == BLACK) sq = sq ^ 56;
    
    switch(pt) {
        case PAWN: return pstPawn[sq];
        case KNIGHT: return pstKnight[sq];
        case BISHOP: return pstBishop[sq];
        case ROOK: return pstRook[sq];
        case QUEEN: return pstQueen[sq];
        case KING: return pstKing[sq];
        default: return 0;
    }
}

int evaluateMaterial(const Position& pos) {
    int score = 0;
    
    for (Color c = WHITE; c <= BLACK; c++) {
        int sign = (c == WHITE) ? 1 : -1;
        
        for (PieceType pt = PAWN; pt <= QUEEN; pt++) {
            int count = popCount(pos.pieces[pieceIndex(c, pt)]);
            score += sign * count * pieceValue(pt);
        }
    }
    
    return score;
}

int evaluatePst(const Position& pos) {
    int score = 0;
    
    for (Color c = WHITE; c <= BLACK; c++) {
        int sign = (c == WHITE) ? 1 : -1;
        
        for (PieceType pt = PAWN; pt <= KING; pt++) {
            Bitboard bb = pos.pieces[pieceIndex(c, pt)];
            while (bb) {
                Square sq = popLsb(bb);
                score += sign * getPst(pt, sq, c);
            }
        }
    }
    
    return score;
}

int evaluateMobility(const Position& pos) {
    int score = 0;
    
    for (Color c = WHITE; c <= BLACK; c++) {
        int sign = (c == WHITE) ? 1 : -1;
        
        Bitboard knights = pos.pieces[pieceIndex(c, KNIGHT)];
        while (knights) {
            Square sq = popLsb(knights);
            Bitboard moves = Bitboards::knightAttacks[sq];
            Bitboard ourOcc = (c == WHITE) ? pos.occWhite : pos.occBlack;
            moves &= ~ourOcc;
            score += sign * popCount(moves) * 4;
        }
        
        Bitboard bishops = pos.pieces[pieceIndex(c, BISHOP)];
        while (bishops) {
            Square sq = popLsb(bishops);
            Bitboard moves = Bitboards::bishopAttacks(sq, pos.occAll);
            Bitboard ourOcc = (c == WHITE) ? pos.occWhite : pos.occBlack;
            moves &= ~ourOcc;
            score += sign * popCount(moves) * 3;
        }
        
        Bitboard rooks = pos.pieces[pieceIndex(c, ROOK)];
        while (rooks) {
            Square sq = popLsb(rooks);
            Bitboard moves = Bitboards::rookAttacks(sq, pos.occAll);
            Bitboard ourOcc = (c == WHITE) ? pos.occWhite : pos.occBlack;
            moves &= ~ourOcc;
            score += sign * popCount(moves) * 2;
        }
    }
    
    return score;
}

int evaluate(const Position& pos) {
    int score = 0;
    
    score += evaluateMaterial(pos);
    score += evaluatePst(pos);
    score += evaluateMobility(pos);
    
    score += 10;
    
    return (pos.sideToMove == WHITE) ? score : -score;
}
