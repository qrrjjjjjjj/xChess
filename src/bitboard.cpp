#include "bitboard.h"

namespace Bitboards {
    Bitboard knightAttacks[64];
    Bitboard kingAttacks[64];
    Bitboard pawnAttacksWhite[64];
    Bitboard pawnAttacksBlack[64];
    
    void init() {
        for (Square sq = 0; sq < 64; sq++) {
            int file = squareFile(sq);
            int rank = squareRank(sq);
            
            knightAttacks[sq] = 0;
            int knightMoves[8][2] = {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}};
            for (auto& m : knightMoves) {
                int nf = file + m[0];
                int nr = rank + m[1];
                if (nf >= 0 && nf < 8 && nr >= 0 && nr < 8) {
                    knightAttacks[sq] |= squareBB(makeSquare(nf, nr));
                }
            }
            
            kingAttacks[sq] = 0;
            for (int df = -1; df <= 1; df++) {
                for (int dr = -1; dr <= 1; dr++) {
                    if (df == 0 && dr == 0) continue;
                    int nf = file + df;
                    int nr = rank + dr;
                    if (nf >= 0 && nf < 8 && nr >= 0 && nr < 8) {
                        kingAttacks[sq] |= squareBB(makeSquare(nf, nr));
                    }
                }
            }
            
            pawnAttacksWhite[sq] = 0;
            if (rank < 7) {
                if (file > 0) pawnAttacksWhite[sq] |= squareBB(makeSquare(file-1, rank+1));
                if (file < 7) pawnAttacksWhite[sq] |= squareBB(makeSquare(file+1, rank+1));
            }
            
            pawnAttacksBlack[sq] = 0;
            if (rank > 0) {
                if (file > 0) pawnAttacksBlack[sq] |= squareBB(makeSquare(file-1, rank-1));
                if (file < 7) pawnAttacksBlack[sq] |= squareBB(makeSquare(file+1, rank-1));
            }
        }
    }
    
    Bitboard slidingAttacks(Square sq, Bitboard occ, int dirs[][2], int numDirs) {
        Bitboard attacks = 0;
        int file = squareFile(sq);
        int rank = squareRank(sq);
        
        for (int i = 0; i < numDirs; i++) {
            int df = dirs[i][0];
            int dr = dirs[i][1];
            int nf = file + df;
            int nr = rank + dr;
            
            while (nf >= 0 && nf < 8 && nr >= 0 && nr < 8) {
                Square target = makeSquare(nf, nr);
                attacks |= squareBB(target);
                if (occ & squareBB(target)) break;
                nf += df;
                nr += dr;
            }
        }
        
        return attacks;
    }
    
    Bitboard bishopAttacks(Square sq, Bitboard occ) {
        int dirs[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
        return slidingAttacks(sq, occ, dirs, 4);
    }
    
    Bitboard rookAttacks(Square sq, Bitboard occ) {
        int dirs[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
        return slidingAttacks(sq, occ, dirs, 4);
    }
    
    Bitboard queenAttacks(Square sq, Bitboard occ) {
        return bishopAttacks(sq, occ) | rookAttacks(sq, occ);
    }
    
    Bitboard attacksTo(Square sq, Bitboard occ, const Position& pos) {
        Bitboard attacks = 0;
        
        attacks |= pawnAttacksWhite[sq] & pos.pieces[pieceIndex(BLACK, PAWN)];
        attacks |= pawnAttacksBlack[sq] & pos.pieces[pieceIndex(WHITE, PAWN)];
        
        attacks |= knightAttacks[sq] & (pos.pieces[pieceIndex(WHITE, KNIGHT)] | 
                                        pos.pieces[pieceIndex(BLACK, KNIGHT)]);
        
        Bitboard bishops = pos.pieces[pieceIndex(WHITE, BISHOP)] | 
                          pos.pieces[pieceIndex(BLACK, BISHOP)];
        attacks |= bishopAttacks(sq, occ) & bishops;
        
        Bitboard rooks = pos.pieces[pieceIndex(WHITE, ROOK)] | 
                        pos.pieces[pieceIndex(BLACK, ROOK)];
        attacks |= rookAttacks(sq, occ) & rooks;
        
        Bitboard queens = pos.pieces[pieceIndex(WHITE, QUEEN)] | 
                         pos.pieces[pieceIndex(BLACK, QUEEN)];
        attacks |= queenAttacks(sq, occ) & queens;
        
        attacks |= kingAttacks[sq] & (pos.pieces[pieceIndex(WHITE, KING)] | 
                                      pos.pieces[pieceIndex(BLACK, KING)]);
        
        return attacks;
    }
    
    bool isSquareAttacked(Square sq, Color attackerColor, Bitboard occ, const Position& pos) {
        if (pawnAttacksWhite[sq] & pos.pieces[pieceIndex(BLACK, PAWN)] && attackerColor == BLACK) return true;
        if (pawnAttacksBlack[sq] & pos.pieces[pieceIndex(WHITE, PAWN)] && attackerColor == WHITE) return true;
        
        if (knightAttacks[sq] & pos.pieces[pieceIndex(attackerColor, KNIGHT)]) return true;
        
        if (bishopAttacks(sq, occ) & pos.pieces[pieceIndex(attackerColor, BISHOP)]) return true;
        
        if (rookAttacks(sq, occ) & pos.pieces[pieceIndex(attackerColor, ROOK)]) return true;
        
        if (queenAttacks(sq, occ) & pos.pieces[pieceIndex(attackerColor, QUEEN)]) return true;
        
        if (kingAttacks[sq] & pos.pieces[pieceIndex(attackerColor, KING)]) return true;
        
        return false;
    }
}
