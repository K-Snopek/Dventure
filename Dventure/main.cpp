#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include "Menu.h"
#include "Game.h"


using namespace std;
using namespace sf;


int main() {
	
	Menu menu;
	menu.dispMenu();
	Game game;
	game.generateMap();
	game.dispGame();



	return 0;
}