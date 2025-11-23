#include "uci.h"
#include "bitboard.h"
#include "zobrist.h"
#include <iostream>

int main() {
    Bitboards::init();
    Zobrist::init();
    
    UciInterface uci;
    uci.loop();
    
    return 0;
}
