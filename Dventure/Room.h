#pragma once

class Room
{
private:
	//Zmienne po³o¿enia
	int x,y;
	//Zmienne wymiarów
	int height,width;


public:
	//Konstruktor i destruktor
	Room(int h, int w);
	virtual ~Room();
	//Metoda ustawiaj¹ca po³ozenie
	void setRoomXY(int sx, int sy);
	//Metoda zwracaj¹ca po³o¿enie X
	int getRoomX();
	//Metoda zwracaj¹ca po³o¿enie Y
	int getRoomY();
	//Metoda zwracaj¹ca wymiar szerokoœæ
	int getRoomWidth();
	//Metoda zwracaj¹ca wymiar d³ugoœæ
	int getRoomHeight();
	


};

