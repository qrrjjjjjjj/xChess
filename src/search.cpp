#include "search.h"
#include "movegen.h"
#include "eval.h"
#include <algorithm>
#include <chrono>
#include <iostream>
#include <cstring>

SearchEngine::SearchEngine() : tt(32), stopSearch(false), nodesSearched(0) {
    std::memset(killerMoves, 0, sizeof(killerMoves));
    std::memset(historyTable, 0, sizeof(historyTable));
}

void SearchEngine::stop() {
    stopSearch = true;
}

int SearchEngine::mvvLva(const Move& m) {
    if (m.captured == 0) return 0;
    return pieceValue(m.captured) * 100 - pieceValue(m.piece);
}

void SearchEngine::orderMoves(std::vector<Move>& moves, const Move& pvMove) {
    for (Move& m : moves) {
        if (m == pvMove) {
            m.score = 1000000;
        } else if (m.captured != 0) {
            m.score = 10000 + mvvLva(m);
        } else if (m.promotion != 0) {
            m.score = 9000 + pieceValue(m.promotion);
        } else {
            m.score = historyTable[pieceIndex(WHITE, m.piece)][m.to];
        }
    }
    
    std::sort(moves.begin(), moves.end(), [](const Move& a, const Move& b) {
        return a.score > b.score;
    });
}

int SearchEngine::quiescence(Position& pos, int alpha, int beta) {
    nodesSearched++;
    
    int standPat = evaluate(pos);
    
    if (standPat >= beta) {
        return beta;
    }
    
    if (standPat > alpha) {
        alpha = standPat;
    }
    
    std::vector<Move> captures = generateCaptures(pos);
    
    for (const Move& m : captures) {
        makeMove(pos, m);
        int value = -quiescence(pos, -beta, -alpha);
        unmakeMove(pos, m);
        
        if (value >= beta) {
            return beta;
        }
        
        if (value > alpha) {
            alpha = value;
        }
    }
    
    return alpha;
}

int SearchEngine::alphaBeta(Position& pos, int depth, int ply, int alpha, int beta, bool isPV) {
    if (stopSearch) return 0;
    
    nodesSearched++;
    
    if (depth <= 0) {
        return quiescence(pos, alpha, beta);
    }
    
    Move ttMove;
    int ttValue;
    if (tt.probe(pos.zobristKey, depth, alpha, beta, ttValue, ttMove)) {
        return ttValue;
    }
    
    bool inCheck = isInCheck(pos, pos.sideToMove);
    if (inCheck) depth++;
    
    std::vector<Move> moves = generateLegalMoves(pos);
    
    if (moves.empty()) {
        if (inCheck) {
            return -VALUE_MATE + ply;
        } else {
            return 0;
        }
    }
    
    orderMoves(moves, ttMove);
    
    int bestValue = -VALUE_INFINITE;
    Move bestMove = moves[0];
    int originalAlpha = alpha;
    
    for (size_t i = 0; i < moves.size(); i++) {
        const Move& m = moves[i];
        
        makeMove(pos, m);
        
        int value;
        if (i == 0) {
            value = -alphaBeta(pos, depth - 1, ply + 1, -beta, -alpha, isPV);
        } else {
            int reduction = 0;
            if (!isPV && depth >= 3 && i >= 4 && m.captured == 0 && m.promotion == 0) {
                reduction = 1;
            }
            
            value = -alphaBeta(pos, depth - 1 - reduction, ply + 1, -alpha - 1, -alpha, false);
            
            if (value > alpha && value < beta) {
                value = -alphaBeta(pos, depth - 1, ply + 1, -beta, -alpha, isPV);
            }
        }
        
        unmakeMove(pos, m);
        
        if (value >= beta) {
            tt.store(pos.zobristKey, value, m, depth, TT_BETA);
            
            if (m.captured == 0) {
                killerMoves[ply][1] = killerMoves[ply][0];
                killerMoves[ply][0] = m;
                historyTable[pieceIndex(pos.sideToMove, m.piece)][m.to] += depth * depth;
            }
            
            return beta;
        }
        
        if (value > bestValue) {
            bestValue = value;
            bestMove = m;
            
            if (value > alpha) {
                alpha = value;
            }
        }
    }
    
    int flag = (bestValue <= originalAlpha) ? TT_ALPHA : TT_EXACT;
    tt.store(pos.zobristKey, bestValue, bestMove, depth, flag);
    
    return bestValue;
}

Move SearchEngine::search(Position& pos, const SearchLimits& limits) {
    stopSearch = false;
    nodesSearched = 0;
    tt.newSearch();
    
    auto startTime = std::chrono::high_resolution_clock::now();
    
    Move bestMove;
    int maxDepth = limits.infinite ? 64 : limits.depth;
    
    for (int depth = 1; depth <= maxDepth; depth++) {
        int value = alphaBeta(pos, depth, 0, -VALUE_INFINITE, VALUE_INFINITE, true);
        
        if (stopSearch) break;
        
        Move pvMove;
        int dummy;
        tt.probe(pos.zobristKey, depth, -VALUE_INFINITE, VALUE_INFINITE, dummy, pvMove);
        bestMove = pvMove;
        
        auto currentTime = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - startTime).count();
        
        std::cout << "info depth " << depth 
                  << " score cp " << value
                  << " nodes " << nodesSearched
                  << " time " << elapsed
                  << " pv " << bestMove.toUci() << std::endl;
        
        if (limits.moveTime > 0 && elapsed >= limits.moveTime) {
            break;
        }
        
        if (limits.nodes > 0 && nodesSearched >= limits.nodes) {
            break;
        }
    }
    
    return bestMove;
}
