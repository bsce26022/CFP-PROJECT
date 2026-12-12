#include "raylib.h"
#include "game.h"
#include "menu.h"
#include "gameplay.h"
#include "match.h"

int main()
{
    InitWindow(COURT_WIDTH, COURT_HEIGHT, "Pong");
    SetTargetFPS(60);

    Game game;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // ----- update -----
        if (game.screen == Screen::Menu)
        {
            updateMainMenu(game);
        }
        else if (game.screen == Screen::Instructions)
        {
            updateInstructions(game);
        }
        else if (game.screen == Screen::Setup)
        {
            if (updateSetup(game) == true)
            {
                startMatch(game);
            }
        }
        else if (game.screen == Screen::Countdown)
        {
            updateCountdown(game, dt);
        }
        else if (game.screen == Screen::Playing)
        {
            if (IsKeyPressed(KEY_P))
            {
                game.screen = Screen::Paused;
            }
            else
            {
                updatePaddles(game, dt);

                Point scorer = updateBall(game, dt);
                if (scorer != Point::None)
                {
                    awardPoint(game, scorer);
                }
            }
        }
        else if (game.screen == Screen::Paused)
        {
            if (IsKeyPressed(KEY_P))
            {
                game.screen = Screen::Playing;
            }
        }
        else if (game.screen == Screen::Results)
        {
            updateResults(game);
        }

        // ----- draw -----
        BeginDrawing();
        ClearBackground(BLACK);

        if (game.screen == Screen::Menu)
        {
            drawMainMenu();
        }
        else if (game.screen == Screen::Instructions)
        {
            drawInstructions();
        }
        else if (game.screen == Screen::Setup)
        {
            drawSetup(game);
        }
        else if (game.screen == Screen::Countdown)
        {
            drawCourt(game);
            drawScoreboard(game);
            drawCountdown(game);
        }
        else if (game.screen == Screen::Playing)
        {
            drawCourt(game);
            drawScoreboard(game);
        }
        else if (game.screen == Screen::Paused)
        {
            drawCourt(game);
            drawScoreboard(game);
            drawPauseScreen();
        }
        else if (game.screen == Screen::Results)
        {
            drawResults(game);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
