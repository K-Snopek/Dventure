#include "Object.h"

class Wall : public Object
{
private:
	//Zmienna sprite'a
	Sprite wallSprite;
	//Zmienna ram obiektu
	FloatRect wallBounds;
	//Zmienne po³o¿enia
    int x,y;
	//Zmienna akcji obiektu
	bool isObjectAction;


public:
	//Konstruktor i destruktor
	Wall(int sx, int sy);
	virtual ~Wall();
	//Metoda do wyœwietlania obiektu
	void rendObject(RenderTarget& target);
	//Metoda to aktualizacji ram obiektu
	void updateObjectBounds();
	//Metoda zwracaj¹ca ramy obiektu
	FloatRect getObjectBounds();
	//Metoda ustawiaj¹ca teksture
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








