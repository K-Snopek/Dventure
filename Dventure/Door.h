#pragma once
#include "Object.h"
class Door : public Object
{
	//Zmienna sprite'a
	Sprite doorSprite;
	//Zmienna ram obiektu
	FloatRect doorBounds;
	//Zmienne po³o¿enia
	int x, y;
	//Zmienna otwarcia drzwi
	bool isDoorOpen;
	//Zmienna akcji obiektu
	bool isObjectAction;

public:
	//Konstruktor i destruktor
	Door(int sx, int sy);
	virtual ~Door();
	//Metoda do wyœwietlania obiektu
	void rendObject(RenderTarget& target);
	//Metoda to aktualizacji ram obiektu
	void updateObjectBounds();
	//Metoda zwracaj¹ca ramy obiektu
	FloatRect getObjectBounds();
	//Metoda ustawiaj¹ca teksture
	void setTexture(Texture& texture);
	//Metoda ustawiaj¹ca sprite'a
	void setSprite();
	//Metoda zwracaj¹ca po³o¿enie X
	int getObjectX();
	//Metoda zwracaj¹ca po³o¿enie Y
	int getObjectY();
	//Metoda akcji na obiekcie
	void objectAction();
	//Metoda zwracaj¹ca akcyjnoœæ obiektu
	bool getIsObjectAction();
};

