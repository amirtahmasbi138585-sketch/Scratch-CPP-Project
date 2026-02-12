#include "Scratch.hpp"
#include <iostream>
#include <SDL2/SDL.h>
#include <fstream>
#include <string>
#include <SDL2/SDL_image.h>
using namespace std;

void logEvent(string message) {
    ofstream logFile("log.txt",ios::app);
    if (logFile.is_open()) {
        logFile << message << endl;
        logFile.close();
    }
    else {
        cerr << "Unable to open log file!" << endl;
    }
}

