#include "raylib.h"
#include "game.h"
#include "menu.h"
#include "gameplay.h"
#include "match.h"

int main()
{
    InitWindow(COURT_WIDTH, COURT_HEIGHT, "Pong");
    SetExitKey(KEY_NULL); // lets menus handle ESC instead of closing the window
    SetTargetFPS(60);

    Game game;

    while (!WindowShouldClose() && game.running)
    {
        float dt = GetFrameTime();

        // ----- update -----
        if (game.currentScreen == MAIN_MENU)
        {
            updateMainMenu(game);
        }
        else if (game.currentScreen == INSTRUCTIONS)
        {
            updateInstructions(game);
        }
        else if (game.currentScreen == SETUP)
        {
            if (updateSetup(game) == true)
            {
                startMatch(game);
            }
        }
        else if (game.currentScreen == COUNTDOWN)
        {
            updateCountdown(game, dt);
        }
        else if (game.currentScreen == GAMEPLAY)
        {
            if (IsKeyPressed(KEY_P))
            {
                game.paused = !game.paused;
            }

            if (game.paused == false)
            {
                updatePaddles(game, dt);

                Point scorer = updateBall(game, dt);
                if (scorer != Point::None)
                {
                    awardPoint(game, scorer);
                }
            }
        }
        else if (game.currentScreen == RESULTS)
        {
            updateResults(game);
        }

        // ----- draw -----
        BeginDrawing();
        ClearBackground(BLACK);

        if (game.currentScreen == MAIN_MENU)
        {
            drawMainMenu();
        }
        else if (game.currentScreen == INSTRUCTIONS)
        {
            drawInstructions();
        }
        else if (game.currentScreen == SETUP)
        {
            drawSetup(game);
        }
        else if (game.currentScreen == COUNTDOWN)
        {
            drawCourt(game);
            drawScoreboard(game);
            drawCountdown(game);
        }
        else if (game.currentScreen == GAMEPLAY)
        {
            drawCourt(game);
            drawScoreboard(game);

            if (game.paused == true)
            {
                drawPauseScreen();
            }
        }
        else if (game.currentScreen == RESULTS)
        {
            drawResults(game);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}