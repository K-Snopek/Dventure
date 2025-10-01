#pragma once
#include "Entity.h"
class Zombie : public Entity
{
private:
	//Zmienna sprite'a
	Sprite zombieSprite;
	//Zmienna ramy
	FloatRect zombieBounds;
	//Zmienna pola wykrywania i ataku
	FloatRect zombieDetectRect;
	//Zmienne po³o¿enia
	int x,y;
	//Metoda ataku
	void attack(Player* player);
	//Metoda aktualizuj¹ca wykrywanie gracza
	void updateZombieDetection(Player* player);
	//Metoda aktualizuj¹ca ramy wykrywania
	void updateZombieDetectRect();
	//Enumeracja i zmienna kierunku patrzenia
	enum facing { Left = 0, Right = 1 };
	facing zombieFacing;
	//Metoda aktualizacji animacji
	void updateAnimation();
	//Metoda aktualizuj¹ca ramy
	void updateEntityBounds();
	//Zmienna ataku
	bool isAttacking;
	//Zmienna zegara ataku
	Clock zombieAttackTimer;
	//Zmienne animacji
	IntRect currentFrameLeft;
	IntRect currentFrameRight;
	//Zmienna obra¿eñ
	int damage;
	//Zmienna otrzymywania obra¿eñ
	bool isTakingDmg;
	//Zmienna zdrowia
	int health;

public:
	//Konstruktor i destruktor
	Zombie(int sx, int sy);
	virtual ~Zombie();
	//Metoda wyœwietlaj¹ca
	void rendEntity(RenderTarget& target);
	//Metoda zwracaj¹ca ramy
	FloatRect getEntityBounds();
	//Metoda ustawiaj¹ca teksturê
	void setTexture(Texture& texture);
	//Metoda ustawiaj¹ca sprite'a
	void setSprite();
	//Metoda otrzymania obra¿eñ
	void takeDamage(int damageDelt);
	//metoda aktualizacji
	void updateEntity(Player* player);
	//Metoda zwracaj¹ca zdrowie
	int getHealth();
	
};

