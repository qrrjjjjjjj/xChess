#!/usr/bin/env python3
import subprocess
import re
import time

def send_command(proc, cmd):
    print(f">>> {cmd}")
    proc.stdin.write(cmd + "\n")
    proc.stdin.flush()

def read_until(proc, keyword, timeout=60):
    start = time.time()
    lines = []
    while time.time() - start < timeout:
        line = proc.stdout.readline().strip()
        if line:
            print(f"<<< {line}")
            lines.append(line)
            if keyword in line:
                return lines
    return lines

def get_bestmove(lines):
    for line in reversed(lines):
        if line.startswith("bestmove"):
            return line.split()[1]
    return None

def play_game(white_depth, black_depth):
    proc = subprocess.Popen(
        ['./lycivchess'],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        bufsize=1
    )
    
    send_command(proc, "uci")
    read_until(proc, "uciok")
    
    send_command(proc, "isready")
    read_until(proc, "readyok")
    
    send_command(proc, "ucinewgame")
    
    moves = []
    
    print("\n" + "="*60)
    print(f"Game: White(depth {white_depth}) vs Black(depth {black_depth})")
    print("="*60 + "\n")
    
    for move_num in range(1, 101):
        is_white = (move_num % 2 == 1)
        depth = white_depth if is_white else black_depth
        side = "White" if is_white else "Black"
        
        print(f"\n--- Move {(move_num+1)//2} ({side}) ---")
        
        position_cmd = "position startpos"
        if moves:
            position_cmd += " moves " + " ".join(moves)
        
        send_command(proc, position_cmd)
        time.sleep(0.1)
        
        send_command(proc, f"go depth {depth}")
        lines = read_until(proc, "bestmove", timeout=120)
        
        bestmove = get_bestmove(lines)
        if not bestmove or bestmove == "(none)":
            print(f"\n{'='*60}")
            print(f"Game Over: {side} has no legal moves")
            print(f"Final position: {' '.join(moves)}")
            print("="*60)
            break
        
        moves.append(bestmove)
        print(f"\n{side} plays: {bestmove}")
        print(f"Position: {' '.join(moves[-10:])}")
        
        if move_num >= 100:
            print(f"\n{'='*60}")
            print("Game drawn by move limit (50 moves)")
            print("="*60)
            break
    
    send_command(proc, "quit")
    proc.wait()
    
    print(f"\n\nFull game PGN-style moves:")
    for i in range(0, len(moves), 2):
        move_pair = f"{i//2 + 1}. {moves[i]}"
        if i+1 < len(moves):
            move_pair += f" {moves[i+1]}"
        print(move_pair)

if __name__ == "__main__":
    play_game(white_depth=6, black_depth=10)
