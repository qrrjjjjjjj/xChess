#include "uci.h"
#include "movegen.h"
#include <iostream>
#include <sstream>
#include <thread>

UciInterface::UciInterface() : running(true) {
    position.setStartPos();
}

void UciInterface::handleUci() {
    std::cout << "id name LycivChess 1.0" << std::endl;
    std::cout << "id author LycivDev" << std::endl;
    std::cout << "option name Hash type spin default 32 min 1 max 2048" << std::endl;
    std::cout << "option name Threads type spin default 1 min 1 max 256" << std::endl;
    std::cout << "uciok" << std::endl;
}

void UciInterface::handleIsReady() {
    std::cout << "readyok" << std::endl;
}

void UciInterface::handleUciNewGame() {
    position.setStartPos();
}

void UciInterface::handlePosition(const std::string& line) {
    std::istringstream iss(line);
    std::string token;
    iss >> token;
    
    if (iss >> token) {
        if (token == "startpos") {
            position.setStartPos();
        } else if (token == "fen") {
            std::string fen;
            for (int i = 0; i < 6; i++) {
                if (iss >> token) {
                    if (token == "moves") break;
                    if (!fen.empty()) fen += " ";
                    fen += token;
                }
            }
            position.parseFen(fen);
        }
        
        if (iss >> token && token == "moves") {
            while (iss >> token) {
                std::vector<Move> legal = generateLegalMoves(position);
                for (const Move& m : legal) {
                    if (m.toUci() == token) {
                        makeMove(position, m);
                        break;
                    }
                }
            }
        }
    }
}

void UciInterface::handleGo(const std::string& line) {
    SearchLimits limits;
    limits.depth = 64;
    limits.moveTime = 0;
    limits.infinite = false;
    limits.nodes = 0;
    
    std::istringstream iss(line);
    std::string token;
    iss >> token;
    
    while (iss >> token) {
        if (token == "depth") {
            iss >> limits.depth;
        } else if (token == "movetime") {
            iss >> limits.moveTime;
        } else if (token == "infinite") {
            limits.infinite = true;
        } else if (token == "nodes") {
            iss >> limits.nodes;
        } else if (token == "wtime" || token == "btime") {
            int time;
            iss >> time;
            if (limits.moveTime == 0) {
                limits.moveTime = time / 30;
            }
        }
    }
    
    Move bestMove = engine.search(position, limits);
    
    std::cout << "bestmove " << bestMove.toUci() << std::endl;
}

void UciInterface::handleStop() {
    engine.stop();
}

void UciInterface::handleQuit() {
    running = false;
}

void UciInterface::loop() {
    std::string line;
    
    while (running && std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string command;
        iss >> command;
        
        if (command == "uci") {
            handleUci();
        } else if (command == "isready") {
            handleIsReady();
        } else if (command == "ucinewgame") {
            handleUciNewGame();
        } else if (command == "position") {
            handlePosition(line);
        } else if (command == "go") {
            handleGo(line);
        } else if (command == "stop") {
            handleStop();
        } else if (command == "quit") {
            handleQuit();
        }
    }
}
