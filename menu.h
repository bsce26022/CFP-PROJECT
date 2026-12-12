#ifndef MENU_H
#define MENU_H

#include <string>
#include <iostream>
#include "game.h"
using namespace std;
 
void updateMainMenu(Game &game);
void drawMainMenu();
void updateInstructions(Game &game);
void drawInstructions();
void editPlayerName(string &name);
bool updateSetup(Game &game);
void drawSetup(Game &game);


#endif