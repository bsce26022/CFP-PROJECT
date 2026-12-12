#include "match.h"
#include <string>
using namespace std;

// starts a new match (also used for Play Again)
void startMatch(Game& game)
{
    game.player1.score = 0;
    game.player2.score = 0;
    game.winner = 0;
    game.paused = false;

    // put both paddles in the middle
    game.player1.paddle.y = 310;
    game.player2.paddle.y = 310;

    game.serveRight = true;
    prepareServe(game);
}

// puts the ball in the middle and starts a 3 second countdown
void prepareServe(Game& game)
{
    game.ball.position.x = 640;
    game.ball.position.y = 360;
    game.ball.speed.x = 0;
    game.ball.speed.y = 0;

    game.countdown = 3;
    game.currentScreen = COUNTDOWN;
}

// counts down, then serves the ball
void updateCountdown(Game& game, float dt)
{
    if (game.paused)
    {
        return;
    }

    game.countdown = game.countdown - dt;

    if (game.countdown <= 0)
    {
        game.countdown = 0;

        if (game.serveRight == true)
        {
            game.ball.speed.x = 400;
        }
        else
        {
            game.ball.speed.x = -400;
        }
        game.ball.speed.y = 0;

        // next serve goes the other way
        if (game.serveRight == true)
        {
            game.serveRight = false;
        }
        else
        {
            game.serveRight = true;
        }

        game.currentScreen = GAMEPLAY;
    }
}

// gives one point to the player who scored
void awardPoint(Game& game, Point scorer)
{
    if (scorer == Point::Player1)
    {
        game.player1.score = game.player1.score + 1;
    }
    else if (scorer == Point::Player2)
    {
        game.player2.score = game.player2.score + 1;
    }
    else
    {
        return;
    }

    // check if someone has reached 10
    if (game.player1.score >= WINNING_SCORE)
    {
        game.winner = 1;
        game.currentScreen = RESULTS;
    }
    else if (game.player2.score >= WINNING_SCORE)
    {
        game.winner = 2;
        game.currentScreen = RESULTS;
    }
    else
    {
        prepareServe(game);
    }
}

// names and scores at the top of the screen
void drawScoreboard(const Game& game)
{
    string leftScore = to_string(game.player1.score);
    string rightScore = to_string(game.player2.score);

    DrawText(game.player1.name.c_str(), 30, 20, 30, GRAY);
    DrawText(leftScore.c_str(), 560, 15, 50, GRAY);
    DrawText(rightScore.c_str(), 700, 15, 50, GRAY);

    int rightNameWidth = MeasureText(game.player2.name.c_str(), 30);
    DrawText(game.player2.name.c_str(), 1250 - rightNameWidth, 20, 30, GRAY);
}

// shows 3, 2, 1 in the middle of the screen
void drawCountdown(const Game& game)
{
    int number = 1;
    if (game.countdown > 2)
    {
        number = 3;
    }
    else if (game.countdown > 1)
    {
        number = 2;
    }

    string text = to_string(number);
    DrawText(text.c_str(), 615, 250, 100, GRAY);
}

void drawPauseScreen()
{
    DrawText("PAUSED", 525, 300, 60, GRAY);
    DrawText("Press P to resume", 510, 380, 30, GRAY);
}

// Play Again or Main Menu buttons
void updateResults(Game& game)
{
    Rectangle playAgainButton = {420, 450, 200, 60};
    Rectangle menuButton = {660, 450, 200, 60};

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();

        if (CheckCollisionPointRec(mouse, playAgainButton))
        {
            startMatch(game);
        }
        if (CheckCollisionPointRec(mouse, menuButton))
        {
            game.currentScreen = MAIN_MENU;
        }
    }
}

// shows the winner, final score and the two buttons
void drawResults(const Game& game)
{
    ClearBackground(BLACK);

    string winnerName;
    if (game.winner == 1)
    {
        winnerName = game.player1.name;
    }
    else
    {
        winnerName = game.player2.name;
    }

    string winText = winnerName + " wins!";
    string scoreText = to_string(game.player1.score) + " - " + to_string(game.player2.score);

    int winWidth = MeasureText(winText.c_str(), 60);
    int scoreWidth = MeasureText(scoreText.c_str(), 50);
    DrawText(winText.c_str(), 640 - winWidth / 2, 220, 60, YELLOW);
    DrawText(scoreText.c_str(), 640 - scoreWidth / 2, 320, 50, WHITE);

    DrawRectangle(420, 450, 200, 60, DARKGRAY);
    DrawText("Play Again", 445, 467, 30, WHITE);

    DrawRectangle(660, 450, 200, 60, DARKGRAY);
    DrawText("Main Menu", 688, 467, 30, WHITE);
}