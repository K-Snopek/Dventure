#include "Zombie.h"

Zombie::Zombie(int sx, int sy)
{
	x = sx;
	y = sy;
	zombieSprite.setPosition(x, y);
	zombieDetectRect.height = 10;
	zombieDetectRect.width = 30;
	zombieFacing = Left;
	isAttacking = false;
	currentFrameRight.left = 0;
	currentFrameLeft.left = 10;
	zombieAttackTimer.restart();
	damage = 2;
	health = 20;
}

Zombie::~Zombie()
{
}

void Zombie::rendEntity(RenderTarget& target)
{
	target.draw(zombieSprite);
}

void Zombie::updateEntityBounds()
{
	this->zombieBounds = zombieSprite.getGlobalBounds();
}

FloatRect Zombie::getEntityBounds()
{
	return zombieBounds;
}

void Zombie::setTexture(Texture& texture)
{
	this->zombieSprite.setTexture(texture);
}

void Zombie::setSprite()
{
	zombieSprite.setTextureRect(IntRect(10, 60, 10, 10));
}

void Zombie::takeDamage(int damageDelt)
{
	isTakingDmg = true;
	health -= damageDelt;
	
	
}

void Zombie::attack(Player* player)
{
	if (zombieAttackTimer.getElapsedTime().asSeconds() > 2) {
		isAttacking = true;
		zombieAttackTimer.restart();
		player->takeDamage(damage);
	}
	else { isAttacking = false; }

}

void Zombie::updateZombieDetection(Player* player)
{
	updateZombieDetectRect();

	if (player->getPlayerBounds().intersects(zombieDetectRect)) {
		if (player->getPlayerBounds().left < zombieBounds.left) {
			zombieFacing = Left;
			attack(player);
			
		}
		else if (player->getPlayerBounds().intersects(zombieDetectRect) && player->getPlayerBounds().left > zombieBounds.left) {
			zombieFacing = Right;
			attack(player);
			
		}
		
	}

	
}

void Zombie::updateZombieDetectRect()
{
	zombieDetectRect.left = (zombieSprite.getPosition().x - 10);
	zombieDetectRect.top = zombieSprite.getPosition().y;
}

void Zombie::updateAnimation()
{
	
		if (zombieFacing == Right) {
			zombieSprite.setTextureRect(IntRect(0, 60, 10, 10));
		}
		if (zombieFacing == Left) {
			zombieSprite.setTextureRect(IntRect(10, 60, 10, 10));
		}

	if (isAttacking == true) {
	
		if (zombieFacing == Right) {
			currentFrameRight.height = 10;
			currentFrameRight.width = 10;
			currentFrameRight.top = 60;
			currentFrameRight.left += 20;
			if (currentFrameRight.left > 20) {
				currentFrameRight.left = 0;

			}

			
			zombieSprite.setTextureRect(currentFrameRight);

		}
		if (zombieFacing == Left) {
			currentFrameLeft.height = 10;
			currentFrameLeft.width = 10;
			currentFrameLeft.top = 60;
			currentFrameLeft.left += 20;
			if (currentFrameLeft.left > 30) {
				currentFrameLeft.left = 10;

			}

			zombieSprite.setTextureRect(currentFrameLeft);

		}
	}
	
	
	if (isTakingDmg == true) {

		if (zombieFacing == Left) {
				zombieSprite.setTextureRect(IntRect(50, 60, 10, 10));

			}
			if (zombieFacing == Right) {
				zombieSprite.setTextureRect(IntRect(40, 60, 10, 10));

			}
			isTakingDmg = false;
    }
	
}

void Zombie::updateEntity(Player* player)
{
	
	updateEntityBounds();
	updateZombieDetection(player);
	updateAnimation();

}

int Zombie::getHealth()
{
	return health;
}
