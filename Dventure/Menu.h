#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <iostream>

using namespace std;
using namespace sf;


class Menu

{
private:
	//Zmienna okna
	RenderWindow menuWindow;
	//Zmiena zdarzenia
	Event menuEvent;
	//Zmienna czcionki
	Font menuFont;
	//Tablica tektstów
	Text menuText[3];
	//Enumeracja s³u¿¹ca do wyboru w menu
	enum menuSelected{PLAY = 0, EXIT = 1 };
	menuSelected selectedButton;

	//Metoda inicjuj¹ca okno
	void initMenuWindow();
	//Metoda inicjuj¹ca czcionkê
	void initFont();
	//Metoda inicjuj¹ca teksty
	void initText();
public:
	//Konstruktor i destruktor
	Menu();
	~Menu();
	//Metoda regowania na zdarzenia w oknie
	void updMenu();
	//Metoda wyœwietlaj¹ca
	void rendMenu();
	//Metoda pokazuj¹ca okno
	void dispMenu();
	//Metody poruszania siê po oknie
	void moveUpMenu();
	void moveDownMenu();




};

