#include "Door.h"

Door::Door(int sx, int sy)
{
	x = sx;
	y = sy;
	doorSprite.setPosition(x, y);
	objectCollision = true;
	isDoorOpen = false;
	isObjectAction = true;
}

Door::~Door()
{
}

void Door::rendObject(RenderTarget& target)
{
	target.draw(doorSprite);
}

void Door::updateObjectBounds()
{
	this->doorBounds = doorSprite.getGlobalBounds();
}

FloatRect Door::getObjectBounds()
{
	return this->doorSprite.getGlobalBounds();
}

void Door::setTexture(Texture& texture)
{
	doorSprite.setTexture(texture);
}

void Door::setSprite()
{
	doorSprite.setTextureRect(IntRect(0, 16, 16, 16));
}

int Door::getObjectX()
{
	return this->x;
}

int Door::getObjectY()
{
	return this->y;
}

void Door::objectAction()
{
	if (isDoorOpen == false){
		doorSprite.setTextureRect(IntRect(16, 16, 16, 16));
	    isDoorOpen = true;
		objectCollision = false;
	}
	else if (isDoorOpen == true) {
		doorSprite.setTextureRect(IntRect(0, 16, 16, 16));
	isDoorOpen = false;
		objectCollision = true;
	}
}

bool Door::getIsObjectAction()
{
	return isObjectAction;
}
