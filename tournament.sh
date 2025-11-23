#!/bin/bash

echo "=== LycivChess Tournament: Depth 6 vs Depth 10 ==="
echo ""

play_game() {
    local white_depth=$1
    local black_depth=$2
    local game_num=$3
    
    echo "Game $game_num: White(depth $white_depth) vs Black(depth $black_depth)"
    
    (
        echo "uci"
        sleep 0.5
        echo "isready"
        sleep 0.5
        echo "ucinewgame"
        
        position="position startpos"
        move_count=0
        
        for move in {1..100}; do
            current_depth=$white_depth
            if [ $((move % 2)) -eq 0 ]; then
                current_depth=$black_depth
            fi
            
            echo "$position"
            echo "go depth $current_depth" 
            
            sleep $((current_depth + 2))
            
            echo "stop"
            sleep 0.3
            
            move_count=$((move_count + 1))
            if [ $move_count -ge 80 ]; then
                echo "Draw by move limit"
                break
            fi
        done
        
        echo "quit"
    ) | ./lycivchess 2>&1 | tee game_${game_num}.log
}

play_game 6 10 1

echo ""
echo "=== Tournament Complete ==="
echo "Check game_1.log for full game"
