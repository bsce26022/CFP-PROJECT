#include "menu.h"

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

}
bool updateSetup(Game &game){

    return true;
}
void drawSetup(Game &game){

}
