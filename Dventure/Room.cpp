#include "Room.h"


Room::Room(int h, int w)
{
	height = h;
	width = w;
	
}

Room::~Room()
{
}

void Room::setRoomXY(int sx, int sy)
{
	x = sx;
	y = sy;
}

int Room::getRoomX()
{
	return x;
}

int Room::getRoomY()
{
	return y;
}

int Room::getRoomWidth()
{
	return width;
}

int Room::getRoomHeight()
{
	return height;
}
