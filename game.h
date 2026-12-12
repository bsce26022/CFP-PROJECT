#ifndef GAME_H
#define GAME_H

#include <string>
#include "raylib.h"

enum GameScreen{
    MAIN_MENU,     // 0
    INSTRUCTIONS,  // 1
    SETUP,         // 2
    GAMEPLAY,      // 3
    RESULTS        // 4
};

struct Player {
    std::string name;
    int score;
    Color paddleColour;   // Raylib struct
    Rectangle paddle;     // Raylib struct
};

struct Ball{
    float radius;
    Color colour;       // Raylib struct
    Vector2 position;   // Raylib struct
    Vector2 speed;
};

struct Game{
    Player player1;
    Player player2;
    Ball ball;
    Color backgroundColour;   // Raylib struct
    GameScreen currentScreen;
    bool running;
    bool paused;
    int winner;  // 0 = no winner decided, 1 = player1 wins, 2 = player2 wins
};



#endif