#include "tt.h"
#include <cstring>

TranspositionTable::TranspositionTable(size_t sizeMB) : generation(0) {
    resize(sizeMB);
}

TranspositionTable::~TranspositionTable() {
    delete[] table;
}

void TranspositionTable::resize(size_t sizeMB) {
    if (table) delete[] table;
    
    size = (sizeMB * 1024 * 1024) / sizeof(TTEntry);
    table = new TTEntry[size];
    clear();
}

void TranspositionTable::clear() {
    std::memset(table, 0, size * sizeof(TTEntry));
}

void TranspositionTable::newSearch() {
    generation++;
}

bool TranspositionTable::probe(uint64_t key, int depth, int alpha, int beta, int& value, Move& bestMove) {
    size_t index = key % size;
    TTEntry& entry = table[index];
    
    if (entry.key != key) {
        return false;
    }
    
    bestMove = entry.bestMove;
    
    if (entry.depth < depth) {
        return false;
    }
    
    if (entry.flag == TT_EXACT) {
        value = entry.value;
        return true;
    }
    
    if (entry.flag == TT_ALPHA && entry.value <= alpha) {
        value = alpha;
        return true;
    }
    
    if (entry.flag == TT_BETA && entry.value >= beta) {
        value = beta;
        return true;
    }
    
    return false;
}

void TranspositionTable::store(uint64_t key, int value, Move bestMove, int depth, int flag) {
    size_t index = key % size;
    TTEntry& entry = table[index];
    
    if (entry.key == 0 || entry.age != generation || depth >= entry.depth) {
        entry.key = key;
        entry.value = value;
        entry.bestMove = bestMove;
        entry.depth = depth;
        entry.flag = flag;
        entry.age = generation;
    }
}
