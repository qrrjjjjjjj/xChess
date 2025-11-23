# LycivChess

High-performance UCI chess engine written in C++.

## Features

- Bitboard representation
- Magic bitboards for sliding piece attacks
- Zobrist hashing
- Transposition table
- Alpha-beta search with quiescence
- Late move reductions (LMR)
- Move ordering (MVV-LVA, killer moves, history heuristic)
- Material + PST + mobility evaluation
- Full UCI protocol support

## Build

```bash
mkdir build
cd build
cmake ..
make
```

## Usage

Run the engine:
```bash
./lycivchess
```

UCI commands:
- `uci` - Initialize engine
- `isready` - Check if ready
- `ucinewgame` - Start new game
- `position startpos moves e2e4 e7e5` - Set position
- `go depth 10` - Search to depth 10
- `go movetime 5000` - Search for 5 seconds
- `quit` - Exit

## File Structure

```
src/
  main.cpp          - Entry point
  util.cpp/h        - Basic types and utilities
  zobrist.cpp/h     - Zobrist hashing
  bitboard.cpp/h    - Bitboard operations
  movegen.cpp/h     - Move generation
  eval.cpp/h        - Position evaluation
  tt.cpp/h          - Transposition table
  search.cpp/h      - Search algorithm
  uci.cpp/h         - UCI interface
```

## Performance

- 500k-2M nodes/second (single thread)
- Estimated strength: 2000-2200 ELO

## License

MIT License
