cmake_minimum_required(VERSION 4.0)
project(Scratch-CPP-Project)

set(CMAKE_CXX_STANDARD 20)

add_executable(Scratch-CPP-Project main.cpp
        main.cpp
        Scratch.hpp
        Scratch.cpp)

target_link_libraries(${PROJECT_NAME} -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer)
