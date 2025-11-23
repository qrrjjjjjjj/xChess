#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <array>

using Square = int;
using Bitboard = uint64_t;
using Color = int;
using PieceType = int;

constexpr int WHITE = 0;
constexpr int BLACK = 1;

constexpr int PAWN = 0;
constexpr int KNIGHT = 1;
constexpr int BISHOP = 2;
constexpr int ROOK = 3;
constexpr int QUEEN = 4;
constexpr int KING = 5;
constexpr int PIECE_TYPE_COUNT = 6;

constexpr int NO_SQUARE = 64;
constexpr int FILE_A = 0;
constexpr int FILE_H = 7;
constexpr int RANK_1 = 0;
constexpr int RANK_8 = 7;

constexpr Bitboard FILE_A_BB = 0x0101010101010101ULL;
constexpr Bitboard FILE_H_BB = 0x8080808080808080ULL;
constexpr Bitboard RANK_1_BB = 0x00000000000000FFULL;
constexpr Bitboard RANK_8_BB = 0xFF00000000000000ULL;

constexpr int CASTLE_WK = 1;
constexpr int CASTLE_WQ = 2;
constexpr int CASTLE_BK = 4;
constexpr int CASTLE_BQ = 8;

constexpr int MOVE_NORMAL = 0;
constexpr int MOVE_EN_PASSANT = 1;
constexpr int MOVE_CASTLE_KING = 2;
constexpr int MOVE_CASTLE_QUEEN = 3;
constexpr int MOVE_PROMOTION = 4;

constexpr int VALUE_PAWN = 100;
constexpr int VALUE_KNIGHT = 320;
constexpr int VALUE_BISHOP = 330;
constexpr int VALUE_ROOK = 500;
constexpr int VALUE_QUEEN = 900;
constexpr int VALUE_MATE = 32000;
constexpr int VALUE_INFINITE = 32767;

struct Move {
    Square from;
    Square to;
    PieceType piece;
    PieceType captured;
    PieceType promotion;
    int flags;
    int score;

    Move() : from(0), to(0), piece(0), captured(0), promotion(0), flags(0), score(0) {}
    
    Move(Square f, Square t, PieceType p, PieceType c = 0, int fl = 0, PieceType pr = 0)
        : from(f), to(t), piece(p), captured(c), promotion(pr), flags(fl), score(0) {}

    bool operator==(const Move& other) const {
        return from == other.from && to == other.to && 
               piece == other.piece && promotion == other.promotion;
    }

    std::string toUci() const;
};

struct Position {
    std::array<Bitboard, 12> pieces;
    Bitboard occWhite;
    Bitboard occBlack;
    Bitboard occAll;
    
    Color sideToMove;
    int castlingRights;
    Square enPassantSquare;
    int halfmoveClock;
    int fullmoveNumber;
    uint64_t zobristKey;
    
    std::vector<uint64_t> history;
    
    Position();
    void clear();
    void setStartPos();
    bool parseFen(const std::string& fen);
    std::string toFen() const;
};

inline int squareFile(Square sq) { return sq & 7; }
inline int squareRank(Square sq) { return sq >> 3; }
inline Square makeSquare(int file, int rank) { return (rank << 3) | file; }
inline Bitboard squareBB(Square sq) { return 1ULL << sq; }

inline int popCount(Bitboard b) {
    return __builtin_popcountll(b);
}

inline Square popLsb(Bitboard& b) {
    Square sq = __builtin_ctzll(b);
    b &= b - 1;
    return sq;
}

inline Square lsb(Bitboard b) {
    return __builtin_ctzll(b);
}

inline Color oppositeColor(Color c) {
    return c ^ 1;
}

inline int pieceIndex(Color c, PieceType pt) {
    return c * 6 + pt;
}

inline int pieceValue(PieceType pt) {
    constexpr int values[6] = {VALUE_PAWN, VALUE_KNIGHT, VALUE_BISHOP, VALUE_ROOK, VALUE_QUEEN, 0};
    return values[pt];
}

std::string moveToString(const Move& m);
Move stringToMove(const std::string& s, const Position& pos);
