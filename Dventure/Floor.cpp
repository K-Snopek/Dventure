#include "Floor.h"



Floor::Floor(int sx, int sy)
{
	x = sx;
	y = sy;
	floorSprite.setPosition(x, y);
	objectCollision = false;
	isObjectAction = false;
}

Floor::~Floor()
{
}

void Floor::rendObject(RenderTarget& target)
{
	target.draw(floorSprite);
}

void Floor::updateObjectBounds()
{
	this->floorBounds = floorSprite.getGlobalBounds();
}

FloatRect Floor::getObjectBounds()
{
	return this->floorSprite.getGlobalBounds();
}

void Floor::setTexture(Texture &texture)
{
	floorSprite.setTexture(texture);
}

void Floor::setSprite()
{
	floorSprite.setTextureRect(IntRect(16, 0, 16, 16));
}

int Floor::getObjectX()
{
	return this->x;
}

int Floor::getObjectY()
{
	return this->y;
}

void Floor::objectAction()
{
}

bool Floor::getIsObjectAction()
{
	return isObjectAction;
}


