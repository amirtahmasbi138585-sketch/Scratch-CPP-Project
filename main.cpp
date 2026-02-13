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

    SDL_Window *window = SDL_CreateWindow("Scratch",SDL_WINDOWPOS_UNDEFINED,SDL_WINDOWPOS_UNDEFINED,0,0,SDL_WINDOW_FULLSCREEN_DESKTOP);
    SDL_Renderer *renderer  =SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);

    //defining the objects
    Sprite cat(renderer,"cat.png",350,250);

    bool running = true;
    SDL_Event event;


    Sprite saveButton(renderer,"Save_Picture.png",70,10);
    saveButton.rect.w = 100;
    saveButton.rect.h = 100;
    Sprite loadButton(renderer,"Load_Picture.png",160,10);

    //main loop
    while (running) {
        while (SDL_PollEvent(&event)) {

            if (event.type==SDL_QUIT) {
                running = false;
            }

            if (event.type==SDL_KEYDOWN){

                switch (event.key.keysym.sym) {

                    case SDLK_ESCAPE:
                        running = false;
                        break;

                    case SDLK_UP: {
                        //Moving the cat Up
                        if (cat.rect.y>0) {
                            cat.rect.y -= 10;
                            logEvent("Moved Up.Y:"+to_string(cat.rect.y));
                        }
                        else {
                            logEvent("Boundary hit:Up wall");
                        }
                        break;
                    }
                        //Moving the cat Down
                    case SDLK_DOWN: {
                        if (cat.rect.y+cat.rect.h<600) {
                            cat.rect.y += 10;
                            logEvent("Moved Down.Y:"+to_string(cat.rect.y));
                        }
                        else {
                            logEvent("Boundary hit:Down wall");
                        }
                        break;
                    }
                        //Moving the cat Right
                    case SDLK_RIGHT: {
                        if (cat.rect.x+cat.rect.w<800) {
                            cat.rect.x += 10;
                            logEvent("Moved Right.X:"+to_string(cat.rect.x));
                        }
                        else {
                            logEvent("Boundary hit:Right wall");
                        }
                        break;
                    }
                        //Moving the cat Left
                    case SDLK_LEFT: {
                        if (cat.rect.x>0) {
                            cat.rect.x -= 10;
                            logEvent("Moved Left.X:"+to_string(cat.rect.x));
                        }
                        else {
                            logEvent("Boundary hit:Left wall");
                        }
                        break;
                    }
                        //Rotating the cat
                    case SDLK_r: {
                        cat.turnRight(15);
                        if (cat.angle==360) {
                            cat.angle=0;
                        }
                        logEvent("the Cat turned Right 15 degrees.angle:"+to_string(cat.angle));
                        break;
                    }
                        //saving the position of the cat
                    case SDLK_s: {
                        ofstream outFile("Project_Save.txt");
                        cat.save(outFile);
                        logEvent("Project saved to Project_Save.txt");
                        cout << "Saved!" << endl;
                        break;
                    }
                        //Loading the position of the cat
                    case SDLK_l: {
                        ifstream inFile("Project_Save.txt");
                        if (inFile) {
                            cat.load(inFile);
                            inFile.close();
                            logEvent("Project loaded from Project_Save.txt");
                            cout << "Loaded!"<<endl;
                        }
                        break;
                    }
                }
            }
            if (event.type==SDL_MOUSEBUTTONDOWN) {
                if (saveButton.checkClicked(event)) {
                    ofstream outFile("Project_Save.txt");
                    cat.save(outFile);
                    logEvent("Project saved to Project_Save.txt");
                    cout << "Saved!" << endl;
                }

                if (loadButton.checkClicked(event)) {
                    ifstream inFile("Project_Save.txt");
                    if (inFile) {
                        cat.load(inFile);
                        inFile.close();
                        logEvent("Project loaded from Project_Save.txt");
                        cout << "Loaded!"<<endl;
                    }
                }
            }

            if (saveButton.isCurserOnBtn()) {
                saveButton.rect.w = 120;
                saveButton.rect.h = 120;
                saveButton.rect.x = 60;
                saveButton.rect.y = 0;
            }
            else {
                saveButton.rect.w = 100;
                saveButton.rect.h = 100;
                saveButton.rect.x = 70;
                saveButton.rect.y = 10;
            }

            if (loadButton.isCurserOnBtn()) {
                loadButton.rect.w = 120;
                loadButton.rect.h = 120;
                loadButton.rect.x = 150;
                loadButton.rect.y = 0;
            }
            else {
                loadButton.rect.w = 100;
                loadButton.rect.h = 100;
                loadButton.rect.x = 160;
                loadButton.rect.y = 10;
            }
        }
        SDL_SetRenderDrawColor(renderer,200,200,200,255);
        SDL_RenderClear(renderer);

        loadButton.draw(renderer);
        saveButton.draw(renderer);

        cat.draw(renderer);
        SDL_RenderPresent(renderer);
    }


    logEvent("---Program Ended---");

    SDL_Quit();
    return 0;
}