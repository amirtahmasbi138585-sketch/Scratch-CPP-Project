#include "Scratch.hpp"
#include <iostream>
#include <SDL2/SDL.h>
#include <fstream>
#include <string>
#include <SDL2/SDL_image.h>
using namespace std;

void logEvent(string message) {
    ofstream logFile("Log.txt",ios::app);
    if (logFile.is_open()) {
        logFile << message << endl;
        logFile.close();
    }
    else {
        cerr << "Unable to open log file!" << endl;
    }
}

Sprite::Sprite(SDL_Renderer *renderer,string filePath,int x,int y) {
    SDL_Surface *tempSurface = IMG_Load(filePath.c_str());
    texture = SDL_CreateTextureFromSurface(renderer,tempSurface);

    SDL_FreeSurface(tempSurface);

    rect = {x,y,100,100};
    angle = 0;
}

void Sprite::draw(SDL_Renderer *renderer) {
    SDL_RenderCopyEx(renderer,texture,NULL,&rect,angle,NULL,SDL_FLIP_NONE);
}

void Sprite::turnRight(double degrees) {
    angle += degrees;
}

void Sprite::save(ofstream &file) {
    if (file.is_open()) {
        file << rect.x << " " << rect.y << " " << angle << " " << name << endl;
    }
}

void Sprite::load(ifstream &file) {
    if (file.is_open()) {
        file >> rect.x >> rect.y >> angle >> name ;
    }
}

bool Sprite::checkClicked(SDL_Event event) {
    int mouseX = event.button.x;
    int mouseY = event.button.y;

    if (mouseX>=rect.x && mouseX <= rect.x+rect.w) {
        if (mouseY>=rect.y && mouseY<=rect.y+rect.h) {
            return true;
        }
    }
    else
        return false;
}

bool Sprite::isCurserOnBtn() {
    int mX,mY;
    SDL_GetMouseState(&mX,&mY);

    if (mX>=rect.x && mX <= rect.x+rect.w && mY>=rect.y && mY<=rect.y+rect.h) {
            return true;
    }
    else
        return false;
}


