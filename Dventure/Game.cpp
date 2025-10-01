#include "Game.h"





Game::Game()
{
	currentGameMode = PLAYING;
	pauseMenuSelected = CONTINUE;
	initGameWindow();
	initPauseMenu();
	initGameTexts();
	initPlayer();
	initTextures();
	srand(time(NULL));


}

Game::~Game()
{
	delete player;
	delete gameEvent;
}



void Game::initGameWindow()
{
	gameWindow.create(VideoMode::getDesktopMode(), "Dventure", Style::Fullscreen);
	gameWindow.setFramerateLimit(60);
}

void Game::initPlayer()
{
	player = new Player;
	playerHeart.setTexture(textureSheet);
	playerHeart.setTextureRect(IntRect(32, 0, 11, 11));
	playerHeart.setScale(3, 3);
	playerHeal.setTexture(textureSheet);
	playerHeal.setTextureRect(IntRect(32, 11, 6, 9));
	playerHeal.setScale(2, 2);


}
void Game::initTextures() {

	if (!textureSheet.loadFromFile("Textures/worldSheet.png")) { cout << "No wall texture found" << endl; }
}

void Game::initPauseMenu()

{
	if (!gameFont.loadFromFile("Font/font.ttf")) { cout << "No font file found"; }
	pauseMenuText[0].setFont(gameFont);
	pauseMenuText[0].setString("PAUSE MENU");
	pauseMenuText[0].setCharacterSize(150);
	pauseMenuText[0].setPosition(gameWindow.getView().getCenter().x - 400, gameWindow.getView().getCenter().y - 300);

	pauseMenuText[1].setFont(gameFont);
	pauseMenuText[1].setString("Continue");
	pauseMenuText[1].setCharacterSize(40);
	pauseMenuText[1].setPosition(gameWindow.getView().getCenter().x - 75, gameWindow.getView().getCenter().y - 30);
	pauseMenuText[1].setOutlineThickness(1);
	pauseMenuText[1].setOutlineColor(Color::Yellow);


	pauseMenuText[2].setFont(gameFont);
	pauseMenuText[2].setString("Exit");
	pauseMenuText[2].setCharacterSize(40);
	pauseMenuText[2].setPosition(gameWindow.getView().getCenter().x - 25, gameWindow.getView().getCenter().y + 50);
	pauseMenuText[2].setOutlineThickness(1);


}
void Game::initGameTexts()
{
	gameTexts.setFont(gameFont);
	gameTexts.setCharacterSize(14);
	gameTexts.setOutlineThickness(1);

	pauseMenuText[3].setFont(gameFont);
	pauseMenuText[3].setString("YOU DIED");
	pauseMenuText[3].setCharacterSize(150);
	pauseMenuText[3].setPosition(gameWindow.getView().getCenter().x - 280, gameWindow.getView().getCenter().y - 300);
	pauseMenuText[3].setFillColor(Color::Red);

	pauseMenuText[4].setFont(gameFont);
	pauseMenuText[4].setString("DUNGEON CLEARED");
	pauseMenuText[4].setCharacterSize(150);
	pauseMenuText[4].setPosition(gameWindow.getView().getCenter().x - 580, gameWindow.getView().getCenter().y - 300);
	pauseMenuText[4].setFillColor(Color::Yellow);

}


void Game::generateMap()
{
	generateStartRoom();
	generateRoomsLeft();
	generateRoomsRight();
	generateRoomsTop();
	generateRoomsBottom();
	generateObjects();
	generateEntities();
	initSprites();
	roomVector.clear();

}


void Game::generateStartRoom()
{
	roomPointer = new Room(80, 80);
	roomVector.push_back(*roomPointer);
	roomPointer = NULL;
	roomVector[0].setRoomXY(1120, 1120);
}



void Game::generateRoomsLeft()
{
	int r = randNumberOfRooms();

	for (int i = 1; i <= r; i++) {
		roomPointer = new Room(randRoomWallLenght(), randRoomWallLenght());
		roomVector.push_back(*roomPointer);
		roomPointer = NULL;
		roomVector[i].setRoomXY((roomVector[i - 1].getRoomX() - roomVector[i].getRoomWidth() + 16), (roomVector[i - 1].getRoomY() + roomVector[i - 1].getRoomHeight() - roomVector[i].getRoomHeight()));
	}
	roomsLeft = roomVector.size() - 1;
	cout << roomsLeft << endl;

}

void Game::generateRoomsRight() {
    int r = randNumberOfRooms();
	int z = roomVector.size();

	roomPointer = new Room(randRoomWallLenght(), randRoomWallLenght());
	roomVector.push_back(*roomPointer);
	roomPointer = NULL;
	roomVector[roomVector.size()-1].setRoomXY((roomVector[0].getRoomX() + roomVector[0].getRoomWidth() -16), roomVector[0].getRoomY() );

	for (int i = roomVector.size() - 1; i <= z + r; i++) {
		roomPointer = new Room(randRoomWallLenght(), randRoomWallLenght());
		roomVector.push_back(*roomPointer);
		roomPointer = NULL;
		roomVector[roomVector.size() - 1].setRoomXY((roomVector[roomVector.size() - 2].getRoomX() + roomVector[roomVector.size() - 2].getRoomWidth() - 16), roomVector[roomVector.size() - 2].getRoomY());
	}

	roomsRight = roomVector.size() - roomsLeft - 1;
	cout << roomsRight << endl;

}
void Game::generateRoomsTop() {
	int r = randNumberOfRooms();
	int z = roomVector.size();
	

	roomPointer = new Room(randRoomWallLenght(), randRoomWallLenght());
	roomVector.push_back(*roomPointer);
	roomPointer = NULL;
	roomVector[roomVector.size() - 1].setRoomXY(roomVector[0].getRoomX(), roomVector[0].getRoomY()- roomVector[roomVector.size() - 1].getRoomHeight() + 16);

	for (int i = roomVector.size() - 1; i <= z + r; i++) {
		roomPointer = new Room(randRoomWallLenght(), randRoomWallLenght());
		roomVector.push_back(*roomPointer);
		roomPointer = NULL;
		roomVector[roomVector.size() - 1].setRoomXY(roomVector[roomVector.size() - 2].getRoomX(), roomVector[roomVector.size() - 2].getRoomY() - roomVector[roomVector.size() - 1].getRoomHeight() + 16);
		roomsTop = roomVector.size() - roomsLeft - roomsRight - 1;
	}
	cout << roomsTop << endl;
}
void Game::generateRoomsBottom() {
	int r = randNumberOfRooms();
	int z = roomVector.size();
	
	roomPointer = new Room(randRoomWallLenght(), randRoomWallLenght());
	roomVector.push_back(*roomPointer);
	roomPointer = NULL;
	roomVector[roomVector.size() - 1].setRoomXY(roomVector[0].getRoomX()+ roomVector[0].getRoomWidth() - roomVector[roomVector.size() - 1].getRoomWidth(), roomVector[0].getRoomY() + roomVector[0].getRoomHeight() - 16);

	for (int i = roomVector.size() - 1; i <= z + r; i++) {
		roomPointer = new Room(randRoomWallLenght(), randRoomWallLenght());
		roomVector.push_back(*roomPointer);
		roomPointer = NULL;
		roomVector[roomVector.size() - 1].setRoomXY(roomVector[roomVector.size() - 2].getRoomX() + roomVector[roomVector.size() - 2].getRoomWidth() - roomVector[roomVector.size() - 1].getRoomWidth(), roomVector[roomVector.size() - 2].getRoomY() + roomVector[roomVector.size() - 2].getRoomHeight() - 16);
		roomsBottom = roomVector.size() - roomsLeft - roomsRight - roomsTop -1;
	}
	cout << roomsBottom << endl;
}

int Game::randNumberOfRooms()
{
	return rand() % maxNumberOfRooms + 4;

}

int Game::randRoomWallLenght()
{
	int size;
	do { size = rand() % maxRoomWallLenght + minRoomWallLenght; } while (size % 16 != 0); return size;
}


void Game::generateObjects()
{
	vector<Object*> aObjectVector;
	
	for (int n = 0; n < roomVector.size(); n++) {

		for (int i = roomVector[n].getRoomX(); i <= roomVector[n].getRoomX() + roomVector[n].getRoomWidth() - 16; i += 16) {
			aObjectVector.push_back(new Wall(i, roomVector[n].getRoomY()));
			
		}
		for (int i = roomVector[n].getRoomX(); i <= roomVector[n].getRoomX() + roomVector[n].getRoomWidth() - 16; i += 16) {
			aObjectVector.push_back(new Wall(i, (roomVector[n].getRoomY() + roomVector[n].getRoomHeight() - 16)));
			
		}
		for (int i = roomVector[n].getRoomY(); i <= roomVector[n].getRoomY() + roomVector[n].getRoomHeight() - 16; i += 16) {
			aObjectVector.push_back(new Wall(roomVector[n].getRoomX(), i));
			
		}
		for (int i = roomVector[n].getRoomY(); i <= roomVector[n].getRoomY() + roomVector[n].getRoomHeight() - 16; i += 16) {
			aObjectVector.push_back(new Wall((roomVector[n].getRoomX() + +roomVector[n].getRoomWidth() - 16), i));
			
		}

		for (int i = roomVector[n].getRoomY() + 16; i <= roomVector[n].getRoomY() + roomVector[n].getRoomHeight() - 32; i += 16) {
			for (int j = roomVector[n].getRoomX() + 16; j <= roomVector[n].getRoomX() + roomVector[n].getRoomWidth() - 32; j += 16) {
				aObjectVector.push_back(new Floor(j, i));
			}
		}

	}

	for (int i = 0; i < aObjectVector.size(); i++) {
		for (int j = (i + 1); j < aObjectVector.size(); j++) {
			if (aObjectVector[i] !=  NULL && aObjectVector[i]->getObjectX() == aObjectVector[j]->getObjectX() && aObjectVector[i]->getObjectY() == aObjectVector[j]->getObjectY()) {
				delete aObjectVector[i];
				aObjectVector[i] = NULL;

			}
		}
	}

	int numberOfDoors;
	int numberOfObjects1=0;
    int numberOfObjects2=0;

	for (int i = 0; i < aObjectVector.size(); i++) {
		if (aObjectVector[i] != NULL) {
			numberOfObjects1++;
		}
	}




	aObjectVector.push_back(new Door(roomVector[0].getRoomX()+ roomVector[0].getRoomWidth()-32, roomVector[0].getRoomY()));
	aObjectVector.push_back(new Door(roomVector[0].getRoomX()+ roomVector[0].getRoomWidth()-16, roomVector[0].getRoomY()+ roomVector[0].getRoomHeight()-32));
	aObjectVector.push_back(new Door(roomVector[0].getRoomX()+16, roomVector[0].getRoomY()+ roomVector[0].getRoomHeight()-16));



	for (int i = 1; i <= roomsLeft; i++) {
		if (roomVector[i].getRoomHeight() > roomVector[i - 1].getRoomHeight()) {
			aObjectVector.push_back(new Door(roomVector[i - 1].getRoomX(), roomVector[i - 1].getRoomY() + 16));

		}
		else { aObjectVector.push_back(new Door(roomVector[i].getRoomX() + roomVector[i].getRoomWidth() - 16, roomVector[i].getRoomY() + 16)); }
	}

	
	for (int i = roomsLeft+2 ; i <= roomsLeft+roomsRight; i++) {
		if (roomVector[i].getRoomHeight() > roomVector[i - 1].getRoomHeight()) {
			aObjectVector.push_back(new Door(roomVector[i - 1].getRoomX()+ roomVector[i - 1].getRoomWidth() - 16, roomVector[i - 1].getRoomY()+ roomVector[i - 1].getRoomHeight()-32));

		}
		else { aObjectVector.push_back(new Door(roomVector[i].getRoomX(), roomVector[i].getRoomY()+ roomVector[i].getRoomHeight() - 32)); }
	}

	for (int i = roomsLeft + roomsRight +2; i <= roomsLeft + roomsRight + roomsTop; i++) {
		if (roomVector[i].getRoomWidth() > roomVector[i - 1].getRoomWidth()) {
			aObjectVector.push_back(new Door((roomVector[i - 1].getRoomX() + roomVector[i - 1].getRoomWidth()-32), roomVector[i - 1].getRoomY()));

		}
		else { aObjectVector.push_back(new Door(roomVector[i].getRoomX() + roomVector[i].getRoomWidth() - 32, roomVector[i].getRoomY()+ roomVector[i].getRoomHeight()- 16)); }
	}

	for (int i = roomsLeft + roomsRight+roomsTop + 2; i <= roomsLeft + roomsRight + roomsTop+roomsBottom; i++) {
		if (roomVector[i].getRoomWidth() > roomVector[i - 1].getRoomWidth()) {
			aObjectVector.push_back(new Door((roomVector[i - 1].getRoomX()+16), roomVector[i - 1].getRoomY()+ roomVector[i - 1].getRoomHeight()-16));

		}
		else { aObjectVector.push_back(new Door(roomVector[i].getRoomX() + 16, roomVector[i].getRoomY())); }

	}


	for (int i = 0; i < aObjectVector.size(); i++) {
		if (aObjectVector[i] != NULL) {
			numberOfObjects2++;
		}
	}

	numberOfDoors = numberOfObjects2 - numberOfObjects1;

	for (int i = aObjectVector.size() - numberOfDoors; i < aObjectVector.size(); i++) {
		for (int j = 0; j <= aObjectVector.size() - numberOfDoors - 1; j++) {
			if (aObjectVector[j] != NULL && aObjectVector[i]->getObjectX() == aObjectVector[j]->getObjectX() && aObjectVector[i]->getObjectY() == aObjectVector[j]->getObjectY()) {
				delete aObjectVector[j];
				aObjectVector[j] = NULL;
			}
		}
	}










	for (int i = 0; i < aObjectVector.size(); i++) {
		if (!aObjectVector[i] == NULL) {
			objectVector.push_back(aObjectVector[i]);
			aObjectVector[i] = NULL;

		}
	}
	aObjectVector.clear();
	aObjectVector.~vector();

	
	
	
}




void Game::generateEntities()
{
	for (int i = 1; i < roomVector.size(); i++) {
		for (int j = 1; j <= randNumberOfEntities(); j++) {
			entityVector.push_back(new Zombie(randEntityX(roomVector[i].getRoomX(),roomVector[i].getRoomWidth()),randEntityX(roomVector[i].getRoomY(),roomVector[i].getRoomHeight())));
		}
	}
	 numberOfEnemies = entityVector.size();
}

int Game::randNumberOfEntities()
{
	return rand() % (maxNumberOfEntities + 1);
}

int Game::randEntityX(int roomX, int roomWidht)
{
	return rand() % (roomWidht - 48) + (roomX + 16);
}

int Game::randEntityY(int roomY, int roomHeight)
{
	return rand() % (roomHeight - 48) + (roomY + 16);
}

void Game::dispGame()
{
	while (gameWindow.isOpen()) {
		if (currentGameMode == PLAYING) {
			updGame();
			rendGame();
		}
		else if (gameWindow.pollEvent(*gameEvent) && currentGameMode == PAUSED) {
			gameWindow.setView(gameWindow.getDefaultView());
			gameWindow.clear();
			for (int i = 0; i < 3; i++) {
				gameWindow.draw(pauseMenuText[i]);
			}


			gameWindow.display();



			if (gameEvent->type == Event::KeyPressed) {
				switch (gameEvent->key.code) {
				case (Keyboard::Up): {if (pauseMenuSelected == EXIT) {
					pauseMenuText[2].setOutlineColor(Color::White);
					pauseMenuSelected = CONTINUE;
					pauseMenuText[1].setOutlineColor(Color::Yellow);
				}; break; }
				case (Keyboard::Down): {if (pauseMenuSelected == CONTINUE) {
					pauseMenuText[1].setOutlineColor(Color::White);
					pauseMenuSelected = EXIT;
					pauseMenuText[2].setOutlineColor(Color::Yellow);}; break; }
				case (Keyboard::Escape): {currentGameMode = PLAYING; break; }
				}
				if (pauseMenuSelected == EXIT && gameEvent->key.code == Keyboard::Enter)
				{
					exit(0);
				}
				if (pauseMenuSelected == CONTINUE && gameEvent->key.code == Keyboard::Enter)
				{
					currentGameMode = PLAYING;
				}
			}
		}

		else if (currentGameMode == DEAD) {
			gameWindow.clear();
			gameWindow.setView(gameWindow.getDefaultView());


			for (int i = 2; i < 4; i++) {
				gameWindow.draw(pauseMenuText[i]);
			}
			pauseMenuSelected = EXIT;
			pauseMenuText[2].setOutlineColor(Color::Yellow);

			if (pauseMenuSelected == EXIT && gameEvent->key.code == Keyboard::Enter)
			{
				exit(0);
			}
			gameWindow.display();

		}
		else if (currentGameMode == WIN) {
			gameWindow.clear();
			gameWindow.setView(gameWindow.getDefaultView());



			gameWindow.draw(pauseMenuText[2]);
			gameWindow.draw(pauseMenuText[4]);

			pauseMenuSelected = EXIT;
			pauseMenuText[2].setOutlineColor(Color::Yellow);

			if (pauseMenuSelected == EXIT && gameEvent->key.code == Keyboard::Enter)
			{
				exit(0);
			}
			gameWindow.display();

		}
	}
}

void Game::updGame()
{

	while (gameWindow.pollEvent(*gameEvent)) {

		if (gameEvent->type == Event::KeyPressed) {
			if (gameEvent->key.code == Keyboard::Escape) {
				currentGameMode = PAUSED;
			}
		}
	}

	countDeltaTime();
	updatePlayer(deltaTime, objectVector);
	updateEntities(player);

}

void Game::countDeltaTime()
{
	deltaTime = clock.restart().asSeconds();
}

void Game::updatePlayer(float deltaTime, vector<Object*> objectVector)
{
	player->updPlayer(deltaTime, objectVector);
	updatePlayerAttack();

}
void Game::updatePlayerAttack()
{
	for (int i = 0; i < entityVector.size(); i++) {
		if (entityVector[i] != NULL) {
			if (entityVector[i]->getEntityBounds().intersects(player->getPlayerAttckRect()) && player->getIsPlayerAttacking() == true) {
				if (entityVector[i]->getEntityBounds().left < player->getPlayerBounds().left && player->getPlayerFacing() == Left) {

					entityVector[i]->takeDamage(5);
				}
				if (entityVector[i]->getEntityBounds().left > player->getPlayerBounds().left && player->getPlayerFacing() == Right) {

					entityVector[i]->takeDamage(5);
				}
			}
		}
	}

}

void Game::updateEntities(Player* player)
{
	for (int i = 0; i < entityVector.size(); i++) {
		if (entityVector[i] != NULL) {
			entityVector[i]->updateEntity(player);
		}
	}
	checkIfDead();
	checkIfWin();
}

void Game::checkIfDead()
{
	for (int i = 0; i < entityVector.size(); i++) {
		if (entityVector[i] != NULL) {
			if (entityVector[i]->getHealth() <= 0) {
				delete entityVector[i];
				entityVector[i] = NULL;
				numberOfEnemies--;
			}
		}
	}
	if (player->getplayerHealth() <= 0) {
		currentGameMode = DEAD;
	}
}

void Game::checkIfWin()
{
	if (numberOfEnemies == 0) {
		currentGameMode = WIN;
	}

}




void Game::rendGame()
{
	gameWindow.clear();

	setPlayerView();
	renderObjects();
	renderEntities();
	renderPlayer();
	dispPlayerHealth();
	gameWindow.display();
}

void Game::initSprites()
{
	for (int i = 0; i < objectVector.size(); i++) {
		objectVector[i]->setTexture(textureSheet);
		objectVector[i]->setSprite();

	}
	for (int i = 0; i < entityVector.size(); i++) {
		entityVector[i]->setTexture(textureSheet);
		entityVector[i]->setSprite();

	}

}





void Game::setPlayerView()
{
	gameWindow.setView(player->getPlayerView());
}



void Game::renderObjects()
{
	for (int i = 0; i < objectVector.size(); i++) {
		objectVector[i]->rendObject(gameWindow);
	}

}


void Game::renderEntities()
{
	for (int i = 0; i < entityVector.size(); i++) {
		if (entityVector[i] != NULL) {
			entityVector[i]->rendEntity(gameWindow);
		}
	}

}

void Game::renderPlayer()
{
	player->rendPlayer(gameWindow);


}

void Game::dispPlayerHealth()
{
	if (player->getplayerHealth() <= 20 && player->getplayerHealth() >= 10) {
		gameTexts.setPosition(gameWindow.getView().getCenter().x + 118, gameWindow.getView().getCenter().y + 57);
	}
	else if (player->getplayerHealth() <= 9) {
		gameTexts.setPosition(gameWindow.getView().getCenter().x + 121, gameWindow.getView().getCenter().y + 57);
	}
	if (player->getplayerHealth() <= 15) {
		playerHeart.setColor(Color(180, 0, 0));
	}
	if (player->getplayerHealth() <= 10) {
		playerHeart.setColor(Color(120, 0, 0));
	}
	if (player->getplayerHealth() <= 5) {
		playerHeart.setColor(Color(80, 0, 0));
	}
	playerHeart.setPosition(gameWindow.getView().getCenter().x + 108, gameWindow.getView().getCenter().y + 51);
	playerHealth = to_string((player->getplayerHealth()));
	gameTexts.setString(playerHealth);
	gameWindow.draw(playerHeart);
	gameWindow.draw(gameTexts);

	if (player->getIsReadToHeal() == true) {
		playerHeal.setPosition(gameWindow.getView().getCenter().x + 88, gameWindow.getView().getCenter().y + 60);
		gameWindow.draw(playerHeal);
	}

}





















































