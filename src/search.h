#pragma once

#include "util.h"
#include "tt.h"
#include <atomic>

struct SearchLimits {
    int depth;
    int moveTime;
    bool infinite;
    uint64_t nodes;
};

class SearchEngine {
public:
    SearchEngine();
    
    Move search(Position& pos, const SearchLimits& limits);
    void stop();
    
    uint64_t getNodes() const { return nodesSearched; }
    
private:
    int alphaBeta(Position& pos, int depth, int ply, int alpha, int beta, bool isPV);
    int quiescence(Position& pos, int alpha, int beta);
    
    void orderMoves(std::vector<Move>& moves, const Move& pvMove);
    int mvvLva(const Move& m);
    
    TranspositionTable tt;
    std::atomic<bool> stopSearch;
    std::atomic<uint64_t> nodesSearched;
    
    Move killerMoves[128][2];
    int historyTable[12][64];
};
