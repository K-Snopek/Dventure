#include "Wall.h"









Wall::Wall(int sx, int sy)
{
	x = sx;
	y = sy;
	wallSprite.setPosition(x, y);
	objectCollision = true;
	isObjectAction = false;
}

Wall::~Wall()
{
}

void Wall::rendObject(RenderTarget& target)
{
	target.draw(wallSprite);
}

void Wall::updateObjectBounds()
{
	this->wallBounds = wallSprite.getGlobalBounds();
}

FloatRect Wall::getObjectBounds()
{
	return this->wallSprite.getGlobalBounds();
}

void Wall::setTexture(Texture &texture)
{
	this->wallSprite.setTexture(texture);
}

void Wall::setSprite()
{
	wallSprite.setTextureRect(IntRect(0, 0, 16, 16));
}

int Wall::getObjectX()
{
	return this->x;
}

int Wall::getObjectY()
{
	return this->y;
}

void Wall::objectAction()
{
}

bool Wall::getIsObjectAction()
{
	return isObjectAction;
}




