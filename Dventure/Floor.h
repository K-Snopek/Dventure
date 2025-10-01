#pragma once
#include "Object.h"



class Floor :  public Object
{
private:
	//Zmienna sprite'a
	Sprite floorSprite;
	//Zmienna ram obiektu
	FloatRect floorBounds;
	//Zmienne po³o¿enia
    int x, y;
	//Zmienna akcji obiektu
	bool isObjectAction;

public:
	//Konstruktor i destruktor
	Floor(int sx, int sy);
	virtual ~Floor();
	//Metoda do wyœwietlania obiektu
	void rendObject(RenderTarget& target);
	//Metoda aktualizuj¹ca ramy
	void updateObjectBounds();
	//Metoda zwracaj¹ca ramy
	FloatRect getObjectBounds();
	//Metoda ustawiaj¹ca teksturê
	void setTexture(Texture &texture);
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

