#include "zobrist.h"
#include <random>

namespace Zobrist {
    uint64_t piece[12][64];
    uint64_t castling[16];
    uint64_t enPassant[8];
    uint64_t sideToMove;
    
    void init() {
        std::mt19937_64 rng(0x5EED);
        
        for (int i = 0; i < 12; i++) {
            for (int j = 0; j < 64; j++) {
                piece[i][j] = rng();
            }
        }
        
        for (int i = 0; i < 16; i++) {
            castling[i] = rng();
        }
        
        for (int i = 0; i < 8; i++) {
            enPassant[i] = rng();
        }
        
        sideToMove = rng();
    }
    
    uint64_t computeKey(const Position& pos) {
        uint64_t key = 0;
        
        for (int c = 0; c < 2; c++) {
            for (int pt = 0; pt < 6; pt++) {
                Bitboard bb = pos.pieces[pieceIndex(c, pt)];
                while (bb) {
                    Square sq = popLsb(bb);
                    key ^= piece[pieceIndex(c, pt)][sq];
                }
            }
        }
        
        key ^= castling[pos.castlingRights];
        
        if (pos.enPassantSquare != NO_SQUARE) {
            key ^= enPassant[squareFile(pos.enPassantSquare)];
        }
        
        if (pos.sideToMove == BLACK) {
            key ^= sideToMove;
        }
        
        return key;
    }
}
