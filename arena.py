#!/usr/bin/env python3
import chess
import chess.engine

engine1 = chess.engine.SimpleEngine.popen_uci("./lycivchess")
engine2 = chess.engine.SimpleEngine.popen_uci("./lycivchess")

board = chess.Board()

print("\n" + str(board) + "\n")

for move_num in range(1, 51):
    if board.is_game_over():
        break
    
    depth = 6 if board.turn else 10
    eng = engine1 if board.turn else engine2
    side = "White" if board.turn else "Black"
    
    print(f"Move {move_num} - {side} thinking (depth {depth})...")
    result = eng.play(board, chess.engine.Limit(depth=depth))
    
    board.push(result.move)
    print(f"{side} plays: {result.move}\n")
    print(board)
    print()

print(f"\nGame Over: {board.result()}")
engine1.quit()
engine2.quit()
