#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <vector>
#include <time.h>
#include <string>
#include <cstdlib>
#include "Player.h"
#include "Object.h"
#include "Room.h"
#include "Wall.h"
#include"Floor.h"
#include "Door.h"
#include "Entity.h"
#include "Zombie.h"



using namespace std;
using namespace sf;


class Game
{private:
	//Zmienna okna
	RenderWindow gameWindow;
	//Zmienna zdarzenia
	Event* gameEvent = new Event;
	//WskaŸnik na gracza
	Player* player;
	//Tablica obiektów
	vector<Object*> objectVector;
	//Zmienna zegarowa potrzebna do czasu delta
	Clock clock;
	//Zmienna czasu delta
	float deltaTime;
	//Kontener pokoi
	vector<Room> roomVector;
	//Wska¿nik na pokój
	Room* roomPointer;
	//Zmienna tekstur swiata
	Texture textureSheet;
	//Enumeracja kierunku gracza
	enum playerFacing { Left = 0, Right = 1 };
	//Zmienna sprite'a serca
	Sprite playerHeart;
	//Zmienna sprite'a leczenia gracza
	Sprite playerHeal;
	//Zmienna waroœci zdrowia gracza
	string playerHealth;

	//enumeracja i zmienna trybu gry
	enum gameMode { PLAYING = 0, PAUSED = 1, DEAD=2 ,WIN = 3};
	gameMode currentGameMode;
	//Enumeracja i zmienna menu w grze
	enum pauseMenu{EXIT = 0, CONTINUE = 1};
	pauseMenu pauseMenuSelected;
	//Zmienne tekstu menu w grze
	Text pauseMenuText[5];
	//Zmienna czcinki
	Font gameFont;
	//Zmienna tekstu w grze
	Text gameTexts;

	//Zmienna maksymalnej d³ugoœci pokoju
	int maxRoomWallLenght = 81;
	//Zmienna minimalnej d³ugoœci pokoju
	int minRoomWallLenght = 80;
	//Zmienna maksymalnej iloœci pokoi w jednej linii
	int maxNumberOfRooms = 5;
	//Zmienna iloœci pokoi w ka¿d¹ stronê
	int roomsLeft=0;
	int roomsTop=0;
	int roomsRight=0;
	int roomsBottom=0;
	//Zmienna maksymalnej iloœci przeciwników na pokój
	int maxNumberOfEntities = 5;
	//Zmienna obecnej iloœci przeciwników
	int numberOfEnemies;

	//Kontener przeciwników
	vector<Entity*> entityVector;





	//Metoda inicjuj¹ca okno
	void initGameWindow();
	//Metoda inicjuj¹ca gracza
	void initPlayer();
	//Metoda uruchamiaj¹ca licznik do zliczania czasu delta
	void countDeltaTime();
	//Metoda tworz¹ca pokój startowy
    void generateStartRoom();
	//Metoda tworz¹ca pokoje w lewo
	void generateRoomsLeft();
	//Metoda tworz¹ca pokoje w górê
	void generateRoomsTop();
	//Metoda tworz¹ca pokoje w prawo
	void generateRoomsRight();
	//Metoda tworz¹ca pokoje w dó³
	void generateRoomsBottom();

	//Metoda tworz¹ca obiekty
	void generateObjects();
	//Metoda towrz¹ca przeciwników
	void generateEntities();


	//Metoda losuj¹ca d³ugoœæ œciany
	int randRoomWallLenght();
	//Metoda losuj¹ca iloœæ pokoi
	int randNumberOfRooms();
	//Metoda losuj¹ca iloœæ przeciwników w pokoju
	int randNumberOfEntities();
	//Zmienna losuj¹ca po³ó¿enie X przeciwników
	int randEntityX(int roomX,int roomWidht);
	//Zmienna losuj¹ca po³ó¿enie Y przeciwników
	int randEntityY(int roomY, int roomHeight);
	//Metoda aktualizuj¹ca atak gracza
	void updatePlayerAttack();
	//Metoda sprawdzaj¹ca zdrowie gracza i przeciwników
	void checkIfDead();
	//Metoda sprawdzaj¹ca wyczyszczenie lochu
	void checkIfWin();
	//Metoda wyœwietlaj¹ca zdrowie gracza
	void dispPlayerHealth();
	//Metoda inicjuj¹ca tekstury
	void initTextures();
	//Metoda inicjuj¹ca sprite'y
	void initSprites();
	//Metoda inicjuj¹ca menu pauzy
	void initPauseMenu();
	//Metoda inicjuj¹ca napisy w trakcie gry
	void initGameTexts();
	//Metoda regowania na zdarzenia w oknie
	void updGame();
	//Metoda wyœwietlaj¹ca
	void rendGame();
	//Metoda steruj¹ca graczem
	void updatePlayer(float deltaTime, vector<Object*> objectVector);
	//Metoda wyœwietlaj¹ca gracza
	void renderPlayer();
	//Metoda wyœwietlaj¹ca obiekty
	void renderObjects();
	//Metoda wyœwietlaj¹ca istoty
	void renderEntities();
	//Metoda ustawiaj¹ca widok gracza
	void setPlayerView();
	//Metoda aktualizacji istot
	void updateEntities(Player* player);
	

public:
	//Konstruktor i destruktor
	Game();
	~Game();
	//Metoda tworz¹ca mapê
	void generateMap();
	//Metoda pokazuj¹ca okno
	void dispGame();
	
	
	
	
	



};

