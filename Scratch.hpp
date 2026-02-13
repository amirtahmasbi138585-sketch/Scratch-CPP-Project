
#ifndef SCRATCH_CPP_PROJECT_SCRATCH_HPP
#define SCRATCH_CPP_PROJECT_SCRATCH_HPP
#include <iostream>
#include <SDL2/SDL.h>
#include <fstream>
#include <string>
#include <SDL2/SDL_image.h>
using namespace std;

void logEvent(string message);

// A class for our cats
class  Sprite {

private:
    string name;
    SDL_Texture *texture;

public:
    SDL_Rect rect;
    double angle;
    float scale;

    //This function will make the cat
    Sprite(SDL_Renderer *renderer,string filePath,int x,int y);

    //drawing the cat
    void draw(SDL_Renderer *renderer);

    //behavior:rotation
    void turnRight(double degrees);

    //Saving the data on Hard Disk
    void save(ofstream &file);

    //Loading data from Hard Disk
    void load(ifstream &file);

    bool checkClicked(SDL_Event event);

    bool isCurserOnBtn();

    //Destructor:to clean memory
    ~Sprite() {
        SDL_DestroyTexture(texture);
    }
};



#endif //SCRATCH_CPP_PROJECT_SCRATCH_HPP