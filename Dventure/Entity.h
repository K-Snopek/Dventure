#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include "Player.h"


using namespace std;
using namespace sf;

class Entity
{private:

 public:
	 //Metoda wyœwietlaj¹ca
	 virtual void rendEntity(RenderTarget& target) = 0;
	 //Metoda aktualizuj¹ca ramy
	 virtual void updateEntityBounds() = 0;
	 //Metoda zwracaj¹ca ramy
	 virtual FloatRect getEntityBounds() = 0;
	 //Metoda ustawiaj¹ca teksturê
	 virtual void setTexture(Texture& texture) = 0;
	 //Metoda ustawiaj¹ca sprite'a
	 virtual void setSprite() = 0;
	 //Metoda otrzymania obra¿eñ
	 virtual void takeDamage(int damageDelt) = 0;
	 //metoda aktualizacji
	 virtual void updateEntity(Player* player)=0;
	 //Metoda aktualizacji animacji
	 virtual void updateAnimation()=0;
	 //Metoda zwracaj¹ca zdrowie
	 virtual int getHealth()=0;




};

