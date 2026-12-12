#include "menu.h"

Color availableColors[8] = {RED, BLUE, GREEN, YELLOW, ORANGE, PURPLE, PINK, WHITE, BLACK};

void colourIndexLimiter(int &index){
    if (index > 7) index = 0;
    else if (index < 0) index = 7;
}


void updateMainMenu(Game &game){
    if (IsKeyPressed(KEY_ENTER) == true){
        game.currentScreen = SETUP;
    }
    else if (IsKeyPressed(KEY_I) == true){
        game.currentScreen = INSTRUCTIONS;
    }
    else if (IsKeyPressed(KEY_ESCAPE) == true){
        game.running = false;
    }
}

void drawMainMenu(){
    ClearBackground(SKYBLUE);   //Match with main and remove from here.

    DrawText("Welcome to PING PONG!", 170, 120, 80, DARKBLUE);
    DrawText("Press 'ENTER' to PLAY", 250, 250, 35, RAYWHITE);
    DrawText("Press 'I' for INSTRUCTIONS", 250, 305, 35, RAYWHITE);
    DrawText("Press 'ESC' to EXIT the game", 250, 360, 35, RAYWHITE);
}

void updateInstructions(Game &game){
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE) == true){
        game.currentScreen = MAIN_MENU;
    }
}

void drawInstructions(){
    ClearBackground(SKYBLUE);   //Match with main and remove from here.

    DrawText("===== INSTRUCTIONS =====", 205, 120, 60, DARKBLUE);
    DrawText("PLAYER 1", 280, 240, 40, RAYWHITE);
    DrawText("PLAYER 2", 750, 240, 40, RAYWHITE);
    DrawText("Hold 'W' to move UP", 200, 300, 30, DARKGRAY);
    DrawText("Hold 'S' to move DOWN", 200, 340, 30, DARKGRAY);
    DrawText("Hold 'UP arrow' to move UP", 645, 300, 30, DARKGRAY);
    DrawText("Hold 'DOWN arrow' to move DOWN", 645, 340, 30, DARKGRAY);

    DrawText("Press 'P' to PAUSE or RESUME the game", 320, 415, 30, DARKGRAY);
    DrawText("FIRST player to reach 10 points WINS!", 230, 500, 40, RAYWHITE);
    DrawText("Press 'BACKSPACE' to return to MAIN MENU", 50, 670, 25, DARKGRAY);
}

void editPlayerName(string &name){
    int key = GetCharPressed();

    while (key > 0){
        if (key >= 32 && key <= 125 && name.length() < 20){
            name += (char)key;
        }
        key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) == true && !name.empty()){
        name.pop_back();
    }
}

bool updateSetup(Game &game){        // for setupSelection:
    if (IsKeyPressed(KEY_UP)){       // 0 = player1 name, 1 = player2 name, 2 = paddle1 colour
        game.SetupSelection--;       // 3 = paddle2 colour, 4 = ball colour, 5 = BG colour, 6 = play
    }
    else if (IsKeyPressed(KEY_DOWN)){
        game.SetupSelection++;
    }

    if (game.SetupSelection < 0){
        game.SetupSelection = 6;
    }
    else if (game.SetupSelection > 6){
        game.SetupSelection = 0;
    }


    if (IsKeyPressed(KEY_RIGHT)){
        if (game.SetupSelection == 2){
            game.Player1ColorIndex++;
        }
        else if (game.SetupSelection == 3){
            game.Player2ColorIndex++;
        }
        else if (game.SetupSelection == 4){
            game.ballColorIndex++;
        }
        else if (game.SetupSelection == 5){
            game.backgroundColorIndex++;
        }
    }
    else if (IsKeyPressed(KEY_LEFT)){
        if (game.SetupSelection == 2){
            game.Player1ColorIndex--;
        }
        else if (game.SetupSelection == 3){
            game.Player2ColorIndex--;
        }
        else if (game.SetupSelection == 4){
            game.ballColorIndex--;
        }
        else if (game.SetupSelection == 5){
            game.backgroundColorIndex--;
        }
    }

    colourIndexLimiter (game.Player1ColorIndex);     // keeps colour array index b/w 0 and 7
    colourIndexLimiter (game.Player2ColorIndex);
    colourIndexLimiter (game.backgroundColorIndex);
    colourIndexLimiter (game.ballColorIndex);

    game.player1.paddleColour = availableColors[game.Player1ColorIndex];
    game.player2.paddleColour = availableColors[game.Player2ColorIndex];
    game.ball.colour = availableColors[game.ballColorIndex];
    game.backgroundColour = availableColors[game.backgroundColorIndex];


    if (game.SetupSelection == 0){
        editPlayerName(game.player1.name);
    }
    else if (game.SetupSelection == 1){
        editPlayerName(game.player2.name);
    }


    if (IsKeyPressed(KEY_BACKSPACE) && game.SetupSelection != 0 && game.SetupSelection != 1){
        game.currentScreen = MAIN_MENU;
        return false;
    }

    if (IsKeyPressed(KEY_ENTER) && game.SetupSelection == 6){
        if (game.player1.name.empty()){
            game.player1.name = "Player 1";
        }

        if (game.player2.name.empty()){
            game.player2.name = "Player 2";
        }

        game.currentScreen = GAMEPLAY;
        return true;
    }

    return false;
}

void drawSetup(Game &game){

    ClearBackground(SKYBLUE);

    DrawText("===== PLAYER SETUP =====", 240, 70, 60, DARKBLUE);

    // Player 1 Name
    if (game.SetupSelection == 0)
        DrawText(">", 180, 180, 35, YELLOW);
    DrawText(TextFormat("PLAYER 1 NAME: %s", game.player1.name.c_str()), 220, 180, 30, DARKGRAY);

    // Player 2 Name
    if (game.SetupSelection == 1)
        DrawText(">", 180, 240, 35, YELLOW);
    DrawText(TextFormat("PLAYER 2 NAME: %s", game.player2.name.c_str()), 220, 240, 30, DARKGRAY);


    // Player 1 Paddle Colour
    if (game.SetupSelection == 2)
        DrawText(">", 180, 300, 35, YELLOW);
    DrawText("PLAYER 1 PADDLE COLOUR:", 220, 300, 30, DARKGRAY);
    DrawRectangle(670, 300, 50, 30, availableColors[game.Player1ColorIndex]);


    // Player 2 Paddle Colour
    if (game.SetupSelection == 3)
        DrawText(">", 180, 360, 35, YELLOW);
    DrawText("PLAYER 2 PADDLE COLOUR:", 220, 360, 30, DARKGRAY);
    DrawRectangle(670, 360, 50, 30, availableColors[game.Player2ColorIndex]);


    // Ball Colour
    if (game.SetupSelection == 4)
        DrawText(">", 180, 420, 35, YELLOW);
    DrawText("BALL COLOUR:", 220, 420, 30, DARKGRAY);
    DrawRectangle(670, 420, 50, 30, availableColors[game.ballColorIndex]);


    // Background Colour
    if (game.SetupSelection == 5)
        DrawText(">", 180, 480, 35, YELLOW);
    DrawText("BACKGROUND COLOUR:", 220, 480, 30, DARKGRAY);
    DrawRectangle(670, 480, 50, 30, availableColors[game.backgroundColorIndex]);


    // Play
    if (game.SetupSelection == 6)
        DrawText(">", 560, 570, 35, YELLOW);
    DrawText("PLAY", 600, 570, 35, RAYWHITE);


    // Instructions
    DrawText("UP/DOWN: SELECT     LEFT/RIGHT: CHANGE", 45, 640, 25, DARKGRAY);
    DrawText("BACKSPACE: MAIN MENU", 45, 680, 25, DARKGRAY);
}
