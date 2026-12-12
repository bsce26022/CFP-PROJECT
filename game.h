#pragma once
#include "raylib.h"
#include <string>

constexpr int COURT_WIDTH =  1280;
constexpr int  COURT_HEIGHT = 720;
constexpr int WINNING_SCORE =10;

enum Screen { Menu,Instructions, Setup, Countdown, Playing, Paused, Results };
enum Point {None, LeftPlayer, RightPlayer};

struct Player{
    std::string name;
    Rectangle paddle; //x and y are the top let corner
    Color colour;
    int score = 0;
};

struct Ball{
    Vector2 position;   //x and y are the centre of the ball
    Vector2 velocity;   // pixels per second
    float radius = 8.0f;
    Color colour = WHITE;
};

struct Game {
    Player leftPlayer {"Player 1", {30, 310, 15, 100}, WHITE, 0};
    Player  rightPlayer {"Player 2", {1235, 310, 15, 100}, WHITE, 0};
    Ball  ball {{640, 360}, {0, 0}, 8.0f, WHITE};
    Color backgroundColour = BLACK;
    Screen screen = Screen::Menu;
    float countdown = 0.0f;  //seconds remaining before serve
    bool  serveRight = true;
};
