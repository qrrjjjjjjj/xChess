#include "movegen.h"
#include "bitboard.h"
#include "zobrist.h"
#include <algorithm>

std::vector<UndoInfo> undoStack;

bool isInCheck(const Position& pos, Color side) {
    Bitboard kingBB = pos.pieces[pieceIndex(side, KING)];
    if (!kingBB) return false;
    Square kingSq = lsb(kingBB);
    return Bitboards::isSquareAttacked(kingSq, oppositeColor(side), pos.occAll, pos);
}

PieceType getPieceAt(const Position& pos, Square sq) {
    Bitboard bb = squareBB(sq);
    for (int c = 0; c < 2; c++) {
        for (int pt = 0; pt < 6; pt++) {
            if (pos.pieces[pieceIndex(c, pt)] & bb) {
                return pt;
            }
        }
    }
    return KING + 1;
}

void addPawnMoves(std::vector<Move>& moves, const Position& pos, Color us) {
    Color them = oppositeColor(us);
    Bitboard pawns = pos.pieces[pieceIndex(us, PAWN)];
    int forward = (us == WHITE) ? 8 : -8;
    int startRank = (us == WHITE) ? 1 : 6;
    int promoRank = (us == WHITE) ? 7 : 0;
    
    while (pawns) {
        Square from = popLsb(pawns);
        int rank = squareRank(from);
        Square to = from + forward;
        
        if (to >= 0 && to < 64 && !(pos.occAll & squareBB(to))) {
            if (rank == promoRank - (us == WHITE ? 1 : -1)) {
                for (int promo = KNIGHT; promo <= QUEEN; promo++) {
                    moves.push_back(Move(from, to, PAWN, 0, MOVE_PROMOTION, promo));
                }
            } else {
                moves.push_back(Move(from, to, PAWN));
                
                if (rank == startRank) {
                    Square to2 = from + 2 * forward;
                    if (to2 >= 0 && to2 < 64 && !(pos.occAll & squareBB(to2))) {
                        moves.push_back(Move(from, to2, PAWN));
                    }
                }
            }
        }
        
        Bitboard attacks = (us == WHITE) ? Bitboards::pawnAttacksWhite[from] : 
                                           Bitboards::pawnAttacksBlack[from];
        Bitboard captureTargets = attacks & (us == WHITE ? pos.occBlack : pos.occWhite);
        
        while (captureTargets) {
            Square capSq = popLsb(captureTargets);
            PieceType captured = getPieceAt(pos, capSq);
            
            if (squareRank(capSq) == promoRank) {
                for (int promo = KNIGHT; promo <= QUEEN; promo++) {
                    moves.push_back(Move(from, capSq, PAWN, captured, MOVE_PROMOTION, promo));
                }
            } else {
                moves.push_back(Move(from, capSq, PAWN, captured));
            }
        }
        
        if (pos.enPassantSquare != NO_SQUARE && (attacks & squareBB(pos.enPassantSquare))) {
            moves.push_back(Move(from, pos.enPassantSquare, PAWN, PAWN, MOVE_EN_PASSANT));
        }
    }
}

void addPieceMoves(std::vector<Move>& moves, const Position& pos, Color us, PieceType pt) {
    Color them = oppositeColor(us);
    Bitboard pieces = pos.pieces[pieceIndex(us, pt)];
    Bitboard ourOcc = (us == WHITE) ? pos.occWhite : pos.occBlack;
    Bitboard theirOcc = (us == WHITE) ? pos.occBlack : pos.occWhite;
    
    while (pieces) {
        Square from = popLsb(pieces);
        Bitboard attacks = 0;
        
        if (pt == KNIGHT) {
            attacks = Bitboards::knightAttacks[from];
        } else if (pt == BISHOP) {
            attacks = Bitboards::bishopAttacks(from, pos.occAll);
        } else if (pt == ROOK) {
            attacks = Bitboards::rookAttacks(from, pos.occAll);
        } else if (pt == QUEEN) {
            attacks = Bitboards::queenAttacks(from, pos.occAll);
        } else if (pt == KING) {
            attacks = Bitboards::kingAttacks[from];
        }
        
        attacks &= ~ourOcc;
        
        while (attacks) {
            Square to = popLsb(attacks);
            PieceType captured = 0;
            
            if (theirOcc & squareBB(to)) {
                captured = getPieceAt(pos, to);
            }
            
            moves.push_back(Move(from, to, pt, captured));
        }
    }
}

void addCastlingMoves(std::vector<Move>& moves, const Position& pos, Color us) {
    if (isInCheck(pos, us)) return;
    
    Color them = oppositeColor(us);
    
    if (us == WHITE) {
        if (pos.castlingRights & CASTLE_WK) {
            if (!(pos.occAll & (squareBB(5) | squareBB(6)))) {
                if (!Bitboards::isSquareAttacked(5, them, pos.occAll, pos) &&
                    !Bitboards::isSquareAttacked(6, them, pos.occAll, pos)) {
                    moves.push_back(Move(4, 6, KING, 0, MOVE_CASTLE_KING));
                }
            }
        }
        
        if (pos.castlingRights & CASTLE_WQ) {
            if (!(pos.occAll & (squareBB(1) | squareBB(2) | squareBB(3)))) {
                if (!Bitboards::isSquareAttacked(2, them, pos.occAll, pos) &&
                    !Bitboards::isSquareAttacked(3, them, pos.occAll, pos)) {
                    moves.push_back(Move(4, 2, KING, 0, MOVE_CASTLE_QUEEN));
                }
            }
        }
    } else {
        if (pos.castlingRights & CASTLE_BK) {
            if (!(pos.occAll & (squareBB(61) | squareBB(62)))) {
                if (!Bitboards::isSquareAttacked(61, them, pos.occAll, pos) &&
                    !Bitboards::isSquareAttacked(62, them, pos.occAll, pos)) {
                    moves.push_back(Move(60, 62, KING, 0, MOVE_CASTLE_KING));
                }
            }
        }
        
        if (pos.castlingRights & CASTLE_BQ) {
            if (!(pos.occAll & (squareBB(57) | squareBB(58) | squareBB(59)))) {
                if (!Bitboards::isSquareAttacked(58, them, pos.occAll, pos) &&
                    !Bitboards::isSquareAttacked(59, them, pos.occAll, pos)) {
                    moves.push_back(Move(60, 58, KING, 0, MOVE_CASTLE_QUEEN));
                }
            }
        }
    }
}

std::vector<Move> generatePseudoLegal(const Position& pos) {
    std::vector<Move> moves;
    Color us = pos.sideToMove;
    
    addPawnMoves(moves, pos, us);
    addPieceMoves(moves, pos, us, KNIGHT);
    addPieceMoves(moves, pos, us, BISHOP);
    addPieceMoves(moves, pos, us, ROOK);
    addPieceMoves(moves, pos, us, QUEEN);
    addPieceMoves(moves, pos, us, KING);
    addCastlingMoves(moves, pos, us);
    
    return moves;
}

void makeMove(Position& pos, const Move& m) {
    UndoInfo undo;
    undo.castlingRights = pos.castlingRights;
    undo.enPassantSquare = pos.enPassantSquare;
    undo.halfmoveClock = pos.halfmoveClock;
    undo.zobristKey = pos.zobristKey;
    undo.captured = m.captured;
    undoStack.push_back(undo);
    
    Color us = pos.sideToMove;
    Color them = oppositeColor(us);
    int ourIdx = pieceIndex(us, m.piece);
    
    pos.pieces[ourIdx] &= ~squareBB(m.from);
    pos.zobristKey ^= Zobrist::piece[ourIdx][m.from];
    
    if (us == WHITE) pos.occWhite &= ~squareBB(m.from);
    else pos.occBlack &= ~squareBB(m.from);
    
    if (m.captured != 0 && m.flags != MOVE_EN_PASSANT) {
        int capIdx = pieceIndex(them, m.captured);
        pos.pieces[capIdx] &= ~squareBB(m.to);
        pos.zobristKey ^= Zobrist::piece[capIdx][m.to];
        if (them == WHITE) pos.occWhite &= ~squareBB(m.to);
        else pos.occBlack &= ~squareBB(m.to);
        pos.halfmoveClock = 0;
    } else if (m.piece == PAWN) {
        pos.halfmoveClock = 0;
    } else {
        pos.halfmoveClock++;
    }
    
    if (m.flags == MOVE_EN_PASSANT) {
        Square capSq = m.to + (us == WHITE ? -8 : 8);
        int capIdx = pieceIndex(them, PAWN);
        pos.pieces[capIdx] &= ~squareBB(capSq);
        pos.zobristKey ^= Zobrist::piece[capIdx][capSq];
        if (them == WHITE) pos.occWhite &= ~squareBB(capSq);
        else pos.occBlack &= ~squareBB(capSq);
    }
    
    if (m.flags == MOVE_CASTLE_KING || m.flags == MOVE_CASTLE_QUEEN) {
        pos.pieces[ourIdx] |= squareBB(m.to);
        pos.zobristKey ^= Zobrist::piece[ourIdx][m.to];
        if (us == WHITE) pos.occWhite |= squareBB(m.to);
        else pos.occBlack |= squareBB(m.to);
        
        int rookIdx = pieceIndex(us, ROOK);
        if (m.flags == MOVE_CASTLE_KING) {
            Square rookFrom = us == WHITE ? 7 : 63;
            Square rookTo = us == WHITE ? 5 : 61;
            pos.pieces[rookIdx] &= ~squareBB(rookFrom);
            pos.pieces[rookIdx] |= squareBB(rookTo);
            pos.zobristKey ^= Zobrist::piece[rookIdx][rookFrom];
            pos.zobristKey ^= Zobrist::piece[rookIdx][rookTo];
            if (us == WHITE) {
                pos.occWhite &= ~squareBB(rookFrom);
                pos.occWhite |= squareBB(rookTo);
            } else {
                pos.occBlack &= ~squareBB(rookFrom);
                pos.occBlack |= squareBB(rookTo);
            }
        } else {
            Square rookFrom = us == WHITE ? 0 : 56;
            Square rookTo = us == WHITE ? 3 : 59;
            pos.pieces[rookIdx] &= ~squareBB(rookFrom);
            pos.pieces[rookIdx] |= squareBB(rookTo);
            pos.zobristKey ^= Zobrist::piece[rookIdx][rookFrom];
            pos.zobristKey ^= Zobrist::piece[rookIdx][rookTo];
            if (us == WHITE) {
                pos.occWhite &= ~squareBB(rookFrom);
                pos.occWhite |= squareBB(rookTo);
            } else {
                pos.occBlack &= ~squareBB(rookFrom);
                pos.occBlack |= squareBB(rookTo);
            }
        }
    } else {
        int destIdx = (m.promotion != 0) ? pieceIndex(us, m.promotion) : ourIdx;
        pos.pieces[destIdx] |= squareBB(m.to);
        pos.zobristKey ^= Zobrist::piece[destIdx][m.to];
        if (us == WHITE) pos.occWhite |= squareBB(m.to);
        else pos.occBlack |= squareBB(m.to);
    }
    
    pos.zobristKey ^= Zobrist::castling[pos.castlingRights];
    if (m.piece == KING) {
        if (us == WHITE) pos.castlingRights &= ~(CASTLE_WK | CASTLE_WQ);
        else pos.castlingRights &= ~(CASTLE_BK | CASTLE_BQ);
    }
    if (m.piece == ROOK) {
        if (m.from == 0) pos.castlingRights &= ~CASTLE_WQ;
        else if (m.from == 7) pos.castlingRights &= ~CASTLE_WK;
        else if (m.from == 56) pos.castlingRights &= ~CASTLE_BQ;
        else if (m.from == 63) pos.castlingRights &= ~CASTLE_BK;
    }
    if (m.to == 0) pos.castlingRights &= ~CASTLE_WQ;
    else if (m.to == 7) pos.castlingRights &= ~CASTLE_WK;
    else if (m.to == 56) pos.castlingRights &= ~CASTLE_BQ;
    else if (m.to == 63) pos.castlingRights &= ~CASTLE_BK;
    pos.zobristKey ^= Zobrist::castling[pos.castlingRights];
    
    if (pos.enPassantSquare != NO_SQUARE) {
        pos.zobristKey ^= Zobrist::enPassant[squareFile(pos.enPassantSquare)];
    }
    pos.enPassantSquare = NO_SQUARE;
    if (m.piece == PAWN && abs(m.to - m.from) == 16) {
        pos.enPassantSquare = (m.from + m.to) / 2;
        pos.zobristKey ^= Zobrist::enPassant[squareFile(pos.enPassantSquare)];
    }
    
    pos.occAll = pos.occWhite | pos.occBlack;
    pos.sideToMove = them;
    pos.zobristKey ^= Zobrist::sideToMove;
    
    if (us == BLACK) pos.fullmoveNumber++;
}

void unmakeMove(Position& pos, const Move& m) {
    UndoInfo undo = undoStack.back();
    undoStack.pop_back();
    
    pos.castlingRights = undo.castlingRights;
    pos.enPassantSquare = undo.enPassantSquare;
    pos.halfmoveClock = undo.halfmoveClock;
    pos.zobristKey = undo.zobristKey;
    
    Color us = oppositeColor(pos.sideToMove);
    Color them = pos.sideToMove;
    
    if (m.flags == MOVE_CASTLE_KING || m.flags == MOVE_CASTLE_QUEEN) {
        int ourIdx = pieceIndex(us, KING);
        pos.pieces[ourIdx] &= ~squareBB(m.to);
        pos.pieces[ourIdx] |= squareBB(m.from);
        
        int rookIdx = pieceIndex(us, ROOK);
        if (m.flags == MOVE_CASTLE_KING) {
            Square rookFrom = us == WHITE ? 7 : 63;
            Square rookTo = us == WHITE ? 5 : 61;
            pos.pieces[rookIdx] &= ~squareBB(rookTo);
            pos.pieces[rookIdx] |= squareBB(rookFrom);
            if (us == WHITE) {
                pos.occWhite &= ~squareBB(m.to);
                pos.occWhite |= squareBB(m.from);
                pos.occWhite &= ~squareBB(rookTo);
                pos.occWhite |= squareBB(rookFrom);
            } else {
                pos.occBlack &= ~squareBB(m.to);
                pos.occBlack |= squareBB(m.from);
                pos.occBlack &= ~squareBB(rookTo);
                pos.occBlack |= squareBB(rookFrom);
            }
        } else {
            Square rookFrom = us == WHITE ? 0 : 56;
            Square rookTo = us == WHITE ? 3 : 59;
            pos.pieces[rookIdx] &= ~squareBB(rookTo);
            pos.pieces[rookIdx] |= squareBB(rookFrom);
            if (us == WHITE) {
                pos.occWhite &= ~squareBB(m.to);
                pos.occWhite |= squareBB(m.from);
                pos.occWhite &= ~squareBB(rookTo);
                pos.occWhite |= squareBB(rookFrom);
            } else {
                pos.occBlack &= ~squareBB(m.to);
                pos.occBlack |= squareBB(m.from);
                pos.occBlack &= ~squareBB(rookTo);
                pos.occBlack |= squareBB(rookFrom);
            }
        }
    } else {
        int destIdx = (m.promotion != 0) ? pieceIndex(us, m.promotion) : pieceIndex(us, m.piece);
        pos.pieces[destIdx] &= ~squareBB(m.to);
        int ourIdx = pieceIndex(us, m.piece);
        pos.pieces[ourIdx] |= squareBB(m.from);
        
        if (us == WHITE) {
            pos.occWhite &= ~squareBB(m.to);
            pos.occWhite |= squareBB(m.from);
        } else {
            pos.occBlack &= ~squareBB(m.to);
            pos.occBlack |= squareBB(m.from);
        }
        
        if (undo.captured != 0) {
            if (m.flags == MOVE_EN_PASSANT) {
                Square capSq = m.to + (us == WHITE ? -8 : 8);
                int capIdx = pieceIndex(them, PAWN);
                pos.pieces[capIdx] |= squareBB(capSq);
                if (them == WHITE) pos.occWhite |= squareBB(capSq);
                else pos.occBlack |= squareBB(capSq);
            } else {
                int capIdx = pieceIndex(them, undo.captured);
                pos.pieces[capIdx] |= squareBB(m.to);
                if (them == WHITE) pos.occWhite |= squareBB(m.to);
                else pos.occBlack |= squareBB(m.to);
            }
        }
    }
    
    pos.occAll = pos.occWhite | pos.occBlack;
    pos.sideToMove = us;
    
    if (us == BLACK) pos.fullmoveNumber--;
}

std::vector<Move> generateLegalMoves(Position& pos) {
    std::vector<Move> pseudo = generatePseudoLegal(pos);
    std::vector<Move> legal;
    
    for (const Move& m : pseudo) {
        makeMove(pos, m);
        if (!isInCheck(pos, oppositeColor(pos.sideToMove))) {
            legal.push_back(m);
        }
        unmakeMove(pos, m);
    }
    
    return legal;
}

std::vector<Move> generateCaptures(Position& pos) {
    std::vector<Move> legal = generateLegalMoves(pos);
    std::vector<Move> captures;
    
    for (const Move& m : legal) {
        if (m.captured != 0 || m.promotion != 0) {
            captures.push_back(m);
        }
    }
    
    return captures;
}
