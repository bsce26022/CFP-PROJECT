
#include "gameplay.h"
#include <cmath>

void updatePaddles(Game& game, float dt)
{
    if (game.paused || game.currentScreen != GAMEPLAY)
        return;

    float paddleSpeed = 400.0f;

    // Player 1 controls
    if (IsKeyDown(KEY_W))
        game.player1.paddle.y -= paddleSpeed * dt;

    if (IsKeyDown(KEY_S))
        game.player1.paddle.y += paddleSpeed * dt;

    // Player 2 controls
    if (IsKeyDown(KEY_UP))
        game.player2.paddle.y -= paddleSpeed * dt;

    if (IsKeyDown(KEY_DOWN))
        game.player2.paddle.y += paddleSpeed * dt;

    // Keep paddles inside the court
    if (game.player1.paddle.y < 0)
        game.player1.paddle.y = 0;

    if (game.player1.paddle.y + game.player1.paddle.height > COURT_HEIGHT)
        game.player1.paddle.y = COURT_HEIGHT - game.player1.paddle.height;

    if (game.player2.paddle.y < 0)
        game.player2.paddle.y = 0;

    if (game.player2.paddle.y + game.player2.paddle.height > COURT_HEIGHT)
        game.player2.paddle.y = COURT_HEIGHT - game.player2.paddle.height;
}






point updateBall(Game& game, float dt)
{
    if (game.paused || game.currentScreen != GAMEPLAY)
        return Point::None;

    Ball& ball = game.ball;

    // Move ball
    ball.position.x += ball.speed.x * dt;
    ball.position.y += ball.speed.y * dt;

    // Top wall collision
    if (ball.position.y - ball.radius <= 0)
    {
        ball.position.y = ball.radius;
        ball.speed.y = fabs(ball.speed.y);
    }

    // Bottom wall collision
    if (ball.position.y + ball.radius >= COURT_HEIGHT)
    {
        ball.position.y = COURT_HEIGHT - ball.radius;
        ball.speed.y = -fabs(ball.speed.y);
    }

    // Left paddle collision
    if (ball.speed.x < 0 &&
        CheckCollisionCircleRec(ball.position, ball.radius,
                                game.player1.paddle))
    {
        ball.position.x = game.player1.paddle.x +
                          game.player1.paddle.width + ball.radius;

        ball.speed.x = fabs(ball.speed.x);

        float paddleCentre = game.player1.paddle.y +
                             game.player1.paddle.height / 2;

        float hitPosition = (ball.position.y - paddleCentre) /
                            (game.player1.paddle.height / 2);

        ball.speed.y = hitPosition * 450.0f;
    }

    // Right paddle collision
    if (ball.speed.x > 0 &&
        CheckCollisionCircleRec(ball.position, ball.radius,
                                game.player2.paddle))
    {
        ball.position.x = game.player2.paddle.x - ball.radius;

        ball.speed.x = -fabs(ball.speed.x);

        float paddleCentre = game.player2.paddle.y +
                             game.player2.paddle.height / 2;

        float hitPosition = (ball.position.y - paddleCentre) /
                            (game.player2.paddle.height / 2);

        ball.speed.y = hitPosition * 450.0f;
    }

    // Ball exits through right side
    if (ball.position.x - ball.radius > COURT_WIDTH)
        return Point::Player1;  // Player 1 scores

    // Ball exits through left side
    if (ball.position.x + ball.radius < 0)
        return Point::Player2;  // Player 2 scores

    return Point::None;
}



void drawCourt(const Game& game)
{
    ClearBackground(game.backgroundColour);

    // Centre line
    for (int y = 0; y < COURT_HEIGHT; y += 30)
    {
        DrawRectangle(COURT_WIDTH / 2 - 3, y, 6, 15, GRAY);
    }

    // Player 1 paddle
    DrawRectangleRec(game.player1.paddle,
                     game.player1.paddleColour);

    // Player 2 paddle
    DrawRectangleRec(game.player2.paddle,
                     game.player2.paddleColour);

    // Ball
    DrawCircleV(game.ball.position,
                game.ball.radius,
                game.ball.colour);
}
