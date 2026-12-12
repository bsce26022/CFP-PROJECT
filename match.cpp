#include "match.h"
#include <string>
using namespace std;

// starts a new match (also used for Play Again)
void startMatch(Game& game)
{
    game.leftPlayer.score = 0;
    game.rightPlayer.score = 0;

    // put both paddles in the middle
    game.leftPlayer.paddle.y = 310;
    game.rightPlayer.paddle.y = 310;

    game.serveRight = true;
    prepareServe(game);
}

// puts the ball in the middle and starts a 3 second countdown
void prepareServe(Game& game)
{
    game.ball.position.x = 640;
    game.ball.position.y = 360;
    game.ball.velocity.x = 0;
    game.ball.velocity.y = 0;

    game.countdown = 3;
    game.screen = Screen::Countdown;
}

// counts down, then serves the ball
void updateCountdown(Game& game, float dt)
{
    game.countdown = game.countdown - dt;

    if (game.countdown <= 0)
    {
        game.countdown = 0;

        if (game.serveRight == true)
        {
            game.ball.velocity.x = 400;
        }
        else
        {
            game.ball.velocity.x = -400;
        }
        game.ball.velocity.y = 0;

        // next serve goes the other way
        if (game.serveRight == true)
        {
            game.serveRight = false;
        }
        else
        {
            game.serveRight = true;
        }

        game.screen = Screen::Playing;
    }
}

// gives one point to the player who scored
void awardPoint(Game& game, Point scorer)
{
    if (scorer == Point::LeftPlayer)
    {
        game.leftPlayer.score = game.leftPlayer.score + 1;
    }
    if (scorer == Point::RightPlayer)
    {
        game.rightPlayer.score = game.rightPlayer.score + 1;
    }

    // check if someone has reached 10
    if (game.leftPlayer.score == WINNING_SCORE || game.rightPlayer.score == WINNING_SCORE)
    {
        game.screen = Screen::Results;
    }
    else
    {
        prepareServe(game);
    }
}

// names and scores at the top of the screen
void drawScoreboard(const Game& game)
{
    string leftScore = to_string(game.leftPlayer.score);
    string rightScore = to_string(game.rightPlayer.score);

    // .c_str() changes the string into text that DrawText can use
    DrawText(game.leftPlayer.name.c_str(), 30, 20, 30, GRAY);
    DrawText(leftScore.c_str(), 560, 15, 50, GRAY);

    DrawText(rightScore.c_str(), 700, 15, 50, GRAY);

    // MeasureText gives the width of the text, so the right name ends at the right edge
    int rightNameWidth = MeasureText(game.rightPlayer.name.c_str(), 30);
    DrawText(game.rightPlayer.name.c_str(), 1250 - rightNameWidth, 20, 30, GRAY);
}

// shows 3, 2, 1 in the middle of the screen
void drawCountdown(const Game& game)
{
    int number = game.countdown + 0.99;   // 3.0 -> 3, 2.5 -> 3, 0.2 -> 1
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

        // checks if the mouse is inside the button
        if (CheckCollisionPointRec(mouse, playAgainButton))
        {
            startMatch(game);
        }
        if (CheckCollisionPointRec(mouse, menuButton))
        {
            game.screen = Screen::Menu;
        }
    }
}

// shows the winner, final score and the two buttons
void drawResults(const Game& game)
{
    string winner;
    if (game.leftPlayer.score == WINNING_SCORE)
    {
        winner = game.leftPlayer.name;
    }
    else
    {
        winner = game.rightPlayer.name;
    }

    string winText = winner + " wins!";
    string scoreText = to_string(game.leftPlayer.score) + " - " + to_string(game.rightPlayer.score);

    // MeasureText gives the width, so we can put the text in the middle
    int winWidth = MeasureText(winText.c_str(), 60);
    int scoreWidth = MeasureText(scoreText.c_str(), 50);
    DrawText(winText.c_str(), 640 - winWidth / 2, 220, 60, YELLOW);
    DrawText(scoreText.c_str(), 640 - scoreWidth / 2, 320, 50, WHITE);

    DrawRectangle(420, 450, 200, 60, DARKGRAY);
    DrawText("Play Again", 445, 467, 30, WHITE);

    DrawRectangle(660, 450, 200, 60, DARKGRAY);
    DrawText("Main Menu", 688, 467, 30, WHITE);
}
