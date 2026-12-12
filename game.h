#ifndef GAME_H
#define GAME_H

constexpr int COURT_WIDTH = 1280;
constexpr int COURT_HEIGHT = 720;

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
    int score = 0;
    Color paddleColour;   // Raylib struct
    Rectangle paddle;     // Raylib struct
}; 




struct Ball{
    float radius = 8.0f;
    Color colour = WHITE;       // Raylib struct
    Vector2 position;   // Raylib struct
    Vector2 speed;
};




struct Game{
    Player player1 {"Player 1", 0, WHITE, {30, 310, 15, 100}};
    Player player2 {"Player 2", 0, WHITE, {1235, 310, 15, 100}};
    Ball ball {8.0f, WHITE, {640, 360}, {0, 0}};
    Color backgroundColour = BLACK;   // Raylib struct
    GameScreen currentScreen = MAIN_MENU;
    bool running = true;
    bool paused = false;
    int winner = 0;  // 0 = no winner decided, 1 = player1 wins, 2 = player2 wins
};







#endif