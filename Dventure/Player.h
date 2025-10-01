#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <vector>
#include "Object.h"



using namespace std;
using namespace sf;

class Player
{private:
	//Zmienna sprite'a gracza
	Sprite playerSprite;
	//Tekstura gracza
	Texture playerTexture;
	//Zmienna widoku
	View playerView;
	//Zmienna wektora poruszania siê gracza
	Vector2f playerVelocity;
	//Zmienna prêdkoœci poruszania siê gracza
	float movementSpeed;
	//Zmienna ram gracza
	FloatRect playerBounds;
	//Zmienne kolizji
	bool tCollision;
	bool bCollision;
	bool rCollision;
	bool lCollision;
	//Enumeracja i zmienna kierunku gracza
	enum facing{Left = 0, Right = 1};
	facing playerFacing;
	//Zmienne animacji
	IntRect currentFrameRight;
	IntRect currentFrameLeft;
	//Zmienna ruchu gracza
	bool isMoving;
	//Zmienna ram czynnoœci
	FloatRect playerActionRect;
	//Zmienna ram ataku
	FloatRect playerAttackRect;
	//Zmienna zegara gracza
	Clock playerTimer;
	//Zmienna zegara animacji gracza
	Clock playerAnimationTimer;
	//Zmienna czy gracz atakuje
	bool isAttacking;
	//Sprite narzêdzia gracza
	Sprite playerTool;
	//Zmienna obra¿eñ gracza
	int playerDamage;
	//Zmiena maksymalnego zdrowia gracza
	const int maxHealth = 20;
	//Zmienna zdrowia gracza
	int health;
	//Zmienna zegara leczenia gracza
	Clock playerHeal;
	//Zmienna czy gracz gotowy do leczenia
	bool isReadyToHeal;
	//Metoda aktualizuj¹ca leczenie gracza
	void updateHeal();


	//Metoda wczytuj¹ca teksturê gracza
	void initPlayerTexture();
	//Metoda wczytuj¹ca sprite'a gracza
	void initPlayerSprite();
	//Metoda inicjuj¹ca widok gracza
	void initPlayerView();
	//Metoda ustawiaj¹ca widok na gracza
	void keepPlayerAsViewCenter();
	//Metoda aktualizuj¹ca ramy gracza
	void updatePlayerBounds();
	//Metoda obs³ugi ruchu gracza
	void updateMovement( float deltaTime);
	//Metoda aktualizacji akcji gracza
	void updateAction(vector<Object*> objectVector);
	//Metoda aktualizacji ram akcji gracza
	void updatePlayerActionRect();
	//Metoda aktualizacji animacji
	void updateAnimation();
	//Metoda aktualizacji ataku
	void updatePlayerAttack();
	//Metoda aktualizacji ram ataku gracza
	void updatePlayerAttackRect();

	

 public:
	 //Konstruktor i destruktor
	 Player();
	 ~Player();
	 //Metoda aktualizacji gracza
	 void updPlayer(float deltaTime, vector<Object*> objectVector);
	 //Metoda wyœwietlaj¹ca gracza
	 void rendPlayer(RenderTarget& target);
	 //Metoda zwracaj¹ca ustawienia widoku gracza
	 View getPlayerView();
	 //Metoda aktualizuj¹ca kolizjê
	 void updateCollision(vector<Object*> objectVector);
	 //Metoda zwracaj¹ca ramy gracza
	 FloatRect getPlayerBounds();
	 //Metoda otrzymywnia obra¿eñ
	 void takeDamage(int damageDelt);
	 //Metoda zwracaj¹ca ramy ataku gracza
	 FloatRect getPlayerAttckRect();
	 //Metoda zwracaj¹ca czy gracz atakuje
	 bool getIsPlayerAttacking();
	 //Metoda zwracaj¹ca kierunek gracza
	 facing getPlayerFacing();
	 //Metoda zwracaj¹ca zdrowie gracza
	 int getplayerHealth();
	 //Metoda zwracaj¹ca gotowoœæ gracza do leczenia
	 bool getIsReadToHeal();
	 
	
	 


};

