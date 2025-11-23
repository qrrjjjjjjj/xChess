#pragma once

#include "search.h"
#include <string>

class UciInterface {
public:
    UciInterface();
    void loop();
    
private:
    void handleUci();
    void handleIsReady();
    void handleUciNewGame();
    void handlePosition(const std::string& line);
    void handleGo(const std::string& line);
    void handleStop();
    void handleQuit();
    
    Position position;
    SearchEngine engine;
    bool running;
};
