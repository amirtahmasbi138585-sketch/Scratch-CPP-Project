#include <iostream>
#include <SDL2/SDL.h>
#include <fstream>
#include <string>
#include <SDL2/SDL_image.h>
#include "Scratch.hpp"


using namespace std;



int main(int argc,char* argv[]) {

    logEvent("---Program Started---");

    if (SDL_Init(SDL_INIT_VIDEO)<0) {
        logEvent("Error:SDL could not initialize.SDL Error:"+string(SDL_GetError()));
        return 1;
    }

    IMG_Init(IMG_INIT_PNG);

    SDL_Window *window = SDL_CreateWindow("Scratch Move Test",100,100,800,600,0);
    SDL_Renderer *renderer  =SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);

    SDL_Surface *tempSurface = IMG_Load("cat.png");
    SDL_Texture *catTexture = SDL_CreateTextureFromSurface(renderer,tempSurface);
    SDL_FreeSurface(tempSurface);

    SDL_Rect catRect = {350,350,100,100};

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type==SDL_QUIT)
                running = false;
            if (event.type==SDL_KEYDOWN){
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                        if (catRect.y>0) {
                            catRect.y -= 10;
                            logEvent("Moved Up.Y:"+to_string(catRect.y));
                        }
                        else {
                            logEvent("Boundary hit:Up wall");
                        }
                        break;
                    case SDLK_DOWN:
                        if (catRect.y+catRect.h<600) {
                            catRect.y += 10;
                            logEvent("Moved Down.Y:"+to_string(catRect.y));
                        }
                        else {
                            logEvent("Boundary hit:Down wall");
                        }
                        break;
                    case SDLK_RIGHT:
                        if (catRect.x+catRect.w<800) {
                            catRect.x += 10;
                            logEvent("Moved Right.X:"+to_string(catRect.x));
                        }
                        else {
                            logEvent("Boundary hit:Right wall");
                        }
                        break;
                    case SDLK_LEFT:
                        if (catRect.x>0) {
                            catRect.x -= 10;
                            logEvent("Moved Left.X:"+to_string(catRect.x));
                        }
                        else {
                            logEvent("Boundary hit:Left wall");
                        }
                        break;
                }
            }
        }
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer,catTexture,NULL,&catRect);

        SDL_RenderPresent(renderer);
    }


    logEvent("---Program Ended---");

    SDL_DestroyTexture(catTexture);
    SDL_Quit();
    return 0;
}