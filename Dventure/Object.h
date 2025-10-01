#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <iostream>


using namespace std;
using namespace sf;

class Object
{
public:
	//Zmienna mówi¹ca o kolizyjnoœci obiektu
	bool objectCollision = false;
	//metoda wyœwietlania obiektu
	virtual void rendObject(RenderTarget& target)=0;
	//Metoda aktualizuj¹ca ramy obiektu
	virtual void updateObjectBounds() = 0;
	//Metoda zwracaj¹ca ramy obiektu
	virtual FloatRect getObjectBounds()=0;
	//Metoda ustawiaj¹ca teksture
	virtual void setTexture(Texture &texture) = 0;
	//Metoda ustawiaj¹ca sprite'a
	virtual void setSprite() = 0;
	//Metoda zwracaj¹ca po³o¿enie X
	virtual int getObjectX()=0;
	//Metoda zwracaj¹ca po³o¿enie Y
	virtual int getObjectY() =0;
	//Metoda akcji na obiekcie
	virtual void objectAction()=0;
	//Metoda zwracaj¹ca akcyjnoœæ obiektu
	virtual bool getIsObjectAction() =0 ;
	
};




