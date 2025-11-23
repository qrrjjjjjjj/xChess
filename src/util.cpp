#include "util.h"
#include <sstream>
#include <cctype>

Position::Position() {
    clear();
}

void Position::clear() {
    pieces.fill(0ULL);
    occWhite = occBlack = occAll = 0ULL;
    sideToMove = WHITE;
    castlingRights = 0;
    enPassantSquare = NO_SQUARE;
    halfmoveClock = 0;
    fullmoveNumber = 1;
    zobristKey = 0;
    history.clear();
}

void Position::setStartPos() {
    parseFen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
}

bool Position::parseFen(const std::string& fen) {
    clear();
    
    std::istringstream ss(fen);
    std::string board, side, castling, ep;
    ss >> board >> side >> castling >> ep >> halfmoveClock >> fullmoveNumber;
    
    int sq = 56;
    for (char c : board) {
        if (c == '/') {
            sq -= 16;
        } else if (isdigit(c)) {
            sq += (c - '0');
        } else {
            Color col = isupper(c) ? WHITE : BLACK;
            c = tolower(c);
            PieceType pt;
            switch(c) {
                case 'p': pt = PAWN; break;
                case 'n': pt = KNIGHT; break;
                case 'b': pt = BISHOP; break;
                case 'r': pt = ROOK; break;
                case 'q': pt = QUEEN; break;
                case 'k': pt = KING; break;
                default: return false;
            }
            pieces[pieceIndex(col, pt)] |= squareBB(sq);
            if (col == WHITE) occWhite |= squareBB(sq);
            else occBlack |= squareBB(sq);
            sq++;
        }
    }
    
    occAll = occWhite | occBlack;
    sideToMove = (side == "w") ? WHITE : BLACK;
    
    castlingRights = 0;
    if (castling.find('K') != std::string::npos) castlingRights |= CASTLE_WK;
    if (castling.find('Q') != std::string::npos) castlingRights |= CASTLE_WQ;
    if (castling.find('k') != std::string::npos) castlingRights |= CASTLE_BK;
    if (castling.find('q') != std::string::npos) castlingRights |= CASTLE_BQ;
    
    if (ep != "-") {
        int file = ep[0] - 'a';
        int rank = ep[1] - '1';
        enPassantSquare = makeSquare(file, rank);
    }
    
    return true;
}

std::string Position::toFen() const {
    std::string fen;
    
    for (int rank = 7; rank >= 0; rank--) {
        int empty = 0;
        for (int file = 0; file < 8; file++) {
            Square sq = makeSquare(file, rank);
            Bitboard bb = squareBB(sq);
            
            bool found = false;
            for (int c = 0; c < 2; c++) {
                for (int pt = 0; pt < 6; pt++) {
                    if (pieces[pieceIndex(c, pt)] & bb) {
                        if (empty > 0) {
                            fen += std::to_string(empty);
                            empty = 0;
                        }
                        char piece = "pnbrqk"[pt];
                        if (c == WHITE) piece = toupper(piece);
                        fen += piece;
                        found = true;
                        break;
                    }
                }
                if (found) break;
            }
            
            if (!found) empty++;
        }
        
        if (empty > 0) fen += std::to_string(empty);
        if (rank > 0) fen += '/';
    }
    
    fen += (sideToMove == WHITE) ? " w " : " b ";
    
    std::string castle;
    if (castlingRights & CASTLE_WK) castle += 'K';
    if (castlingRights & CASTLE_WQ) castle += 'Q';
    if (castlingRights & CASTLE_BK) castle += 'k';
    if (castlingRights & CASTLE_BQ) castle += 'q';
    fen += castle.empty() ? "- " : castle + " ";
    
    if (enPassantSquare == NO_SQUARE) {
        fen += "- ";
    } else {
        fen += char('a' + squareFile(enPassantSquare));
        fen += char('1' + squareRank(enPassantSquare));
        fen += ' ';
    }
    
    fen += std::to_string(halfmoveClock) + " ";
    fen += std::to_string(fullmoveNumber);
    
    return fen;
}

std::string Move::toUci() const {
    std::string s;
    s += char('a' + squareFile(from));
    s += char('1' + squareRank(from));
    s += char('a' + squareFile(to));
    s += char('1' + squareRank(to));
    
    if (promotion != 0) {
        s += "nbrq"[promotion - 1];
    }
    
    return s;
}

std::string moveToString(const Move& m) {
    return m.toUci();
}

Move stringToMove(const std::string& s, const Position& pos) {
    if (s.length() < 4) return Move();
    
    int fromFile = s[0] - 'a';
    int fromRank = s[1] - '1';
    int toFile = s[2] - 'a';
    int toRank = s[3] - '1';
    
    Square from = makeSquare(fromFile, fromRank);
    Square to = makeSquare(toFile, toRank);
    
    PieceType promo = 0;
    if (s.length() == 5) {
        switch(s[4]) {
            case 'n': promo = KNIGHT; break;
            case 'b': promo = BISHOP; break;
            case 'r': promo = ROOK; break;
            case 'q': promo = QUEEN; break;
        }
    }
    
    return Move(from, to, 0, 0, 0, promo);
}
