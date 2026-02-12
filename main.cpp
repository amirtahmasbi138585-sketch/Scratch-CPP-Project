#include <iostream>
#include <SDL2/SDL.h>
#include <fstream>
#include <string>

using namespace std;

void logEvent(string message){
    ofstream logFile("log.txt",ios::app);

    if (logFile.is_open()){
        logFile << message << endl;
        logFile.close();
    }
    else{
        cerr << "Unable to open log file!" << endl;
    }
}

int main(int argc,char* argv[]) {

    logEvent("---Program Started---");

    if (SDL_Init(SDL_INIT_VIDEO)<0) {
        logEvent("Error:SDL could not initialize.SDL Error:"+string(SDL_GetError()));
        return 1;
    }

    logEvent("---Program Ended---");

    return 0;
}