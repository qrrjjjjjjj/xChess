#pragma once

#include "util.h"

constexpr int TT_EXACT = 0;
constexpr int TT_ALPHA = 1;
constexpr int TT_BETA = 2;

struct TTEntry {
    uint64_t key;
    int value;
    Move bestMove;
    int depth;
    int flag;
    uint8_t age;
};

class TranspositionTable {
public:
    TranspositionTable(size_t sizeMB = 32);
    ~TranspositionTable();
    
    void resize(size_t sizeMB);
    void clear();
    void newSearch();
    
    bool probe(uint64_t key, int depth, int alpha, int beta, int& value, Move& bestMove);
    void store(uint64_t key, int value, Move bestMove, int depth, int flag);
    
private:
    TTEntry* table;
    size_t size;
    uint8_t generation;
};
