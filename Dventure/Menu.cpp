#include "Menu.h"

void Menu::initMenuWindow()
{
	menuWindow.create(VideoMode(800, 400), "Dventure", Style::None);
	selectedButton = PLAY;
}

void Menu::initFont()
{
	if (!menuFont.loadFromFile("Font/font.ttf")) { cout << "No font file found"; }
}

void Menu::initText()
{
	menuText[0].setFont(menuFont);
	menuText[0].setString("DVENTURE");
	menuText[0].setCharacterSize(150);
	menuText[0].setPosition(75, 25);

	menuText[1].setFont(menuFont);
	menuText[1].setString("Play");
	menuText[1].setCharacterSize(40);
	menuText[1].setPosition(360, 250);
	menuText[1].setOutlineThickness(1);
	menuText[1].setOutlineColor(Color::Yellow);


	menuText[2].setFont(menuFont);
	menuText[2].setString("Exit");
	menuText[2].setCharacterSize(40);
	menuText[2].setPosition(365, 310);
	menuText[2].setOutlineThickness(1);

}

Menu::Menu()
{
	initMenuWindow();
	initFont();
	initText();
}

Menu::~Menu()
{
}


void Menu::updMenu()
{
	while (menuWindow.pollEvent(menuEvent)) {
		if (menuEvent.type == Event::KeyPressed) {
			switch (menuEvent.key.code) {
			case (Keyboard::Up): {moveUpMenu(); break; }
			case (Keyboard::Down): {moveDownMenu(); break; }
			}
		   if (selectedButton == EXIT && menuEvent.key.code == Keyboard::Enter) 
		   {
			   exit(0);
		   }
		   if (selectedButton == PLAY && menuEvent.key.code == Keyboard::Enter)
		   {
			   menuWindow.close();
		   }

		}
	}
}


void Menu::rendMenu()
{
	menuWindow.clear();
	for (int i = 0; i <= 2;i++) {
		menuWindow.draw(menuText[i]);
	}
	menuWindow.display();
}

void Menu::dispMenu()
{
	
	while (menuWindow.isOpen()) {
		updMenu();
		rendMenu();
	}
}

void Menu::moveUpMenu()
{
	if (selectedButton == EXIT) {
		menuText[2].setOutlineColor(Color::White);
		selectedButton=PLAY;
		menuText[1].setOutlineColor(Color::Yellow);
	}
}

void Menu::moveDownMenu()
{
	if (selectedButton == PLAY) {
		menuText[1].setOutlineColor(Color::White);
		selectedButton=EXIT;
		menuText[2].setOutlineColor(Color::Yellow);
	}
}
