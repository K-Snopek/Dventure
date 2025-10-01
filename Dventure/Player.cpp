#include "Player.h"


Player::Player()
{
	initPlayerTexture();
	initPlayerSprite();
	playerSprite.setPosition(1152, 1152);
	initPlayerView();
	movementSpeed = 40.f;
	playerVelocity.y = 0.f;
	playerVelocity.x = 0.f;
	tCollision = false;
	bCollision = false;
	rCollision = false;
	lCollision = false;
	playerActionRect.height = 18;
	playerActionRect.width = 18;
	isMoving = false;
	isAttacking = false;
	playerAnimationTimer.restart();
	playerFacing = Left;
	currentFrameRight.top = 0;
	currentFrameRight.left = 0;
	
	currentFrameLeft.top = 0;
	currentFrameLeft.left = 70;
	playerAttackRect.height = 10;
	playerAttackRect.width = 30;
	playerDamage = 5;
	health = maxHealth;
	isReadyToHeal = true;
	playerHeal.restart();
	
}
Player::~Player()
{
}
void Player::updateMovement(float deltaTime)
{

	if (Keyboard::isKeyPressed(Keyboard::Left) && lCollision == false) { playerFacing = Left; playerVelocity.x = -movementSpeed * deltaTime; isMoving = true; }
	else if (Keyboard::isKeyPressed(Keyboard::Right) && rCollision == false ) { playerFacing = Right; playerVelocity.x = movementSpeed * deltaTime; isMoving = true; }
	else if (Keyboard::isKeyPressed(Keyboard::Up) && tCollision == false ) { playerVelocity.y = -movementSpeed * deltaTime; isMoving = true;}
	else if (Keyboard::isKeyPressed(Keyboard::Down) && bCollision == false ) { playerVelocity.y = movementSpeed * deltaTime; isMoving = true;}
	else { isMoving = false; }
	if (Keyboard::isKeyPressed(Keyboard::Space) && playerTimer.getElapsedTime().asSeconds() > 1){isAttacking = true;}
	else{isAttacking = false;}
		playerSprite.move(playerVelocity);
		playerVelocity.y = 0.f;
		playerVelocity.x = 0.f;



	}

void Player::updateAction( vector<Object*> objectVector)
{
	
	
	if (Keyboard::isKeyPressed(Keyboard::E)) {
		for (int i = 0; i < objectVector.size(); i++) {
			objectVector[i]->updateObjectBounds();
			updatePlayerActionRect();

			if (objectVector[i]->getIsObjectAction() == true && objectVector[i]->getObjectBounds().intersects(playerActionRect) && playerTimer.getElapsedTime().asSeconds() > 1) {

				objectVector[i]->objectAction();
				playerTimer.restart();


			}
		}
	}
	
}

void Player::updatePlayerActionRect()
{
	playerActionRect.left = playerSprite.getPosition().x - 4;
	playerActionRect.top = playerSprite.getPosition().y - 4;

}

void Player::updateAnimation()
{
	if (isMoving == false) {

		if (playerFacing == Right) {
			playerSprite.setTextureRect(IntRect(10, 32, 10, 10));
		}
		if (playerFacing == Left) {
			playerSprite.setTextureRect(IntRect(40, 32, 10, 10));
		}
	}


	

	if (isMoving == true) {

		
	    if (playerAnimationTimer.getElapsedTime().asSeconds() > 0.3f && playerFacing == Right) {
			currentFrameRight.height = 10;
			currentFrameRight.width = 10;
			currentFrameRight.top = 32;
			currentFrameRight.left += 10;
			if (currentFrameRight.left > 30) {
				currentFrameRight.left = 0;
				
			}
			playerAnimationTimer.restart();
			playerSprite.setTextureRect(currentFrameRight);
			
		}
		else if (playerAnimationTimer.getElapsedTime().asSeconds() > 0.3f && playerFacing == Left) {
			currentFrameLeft.height = 10;
			currentFrameLeft.width = 10;
			currentFrameLeft.top = 32;
			currentFrameLeft.left -= 10;
			if (currentFrameLeft.left < 40) {
				currentFrameLeft.left = 70;

			}
			playerAnimationTimer.restart();
			playerSprite.setTextureRect(currentFrameLeft);

		}


	}
	if (isAttacking == true) {
		if ( playerFacing == Right) {
			currentFrameRight.height = 5;
			currentFrameRight.width = 3;
			currentFrameRight.top = 52;
			currentFrameRight.left = 0;
			playerSprite.setTextureRect(IntRect(0, 42, 10, 10));
			playerTool.setPosition(playerSprite.getGlobalBounds().left + 6, playerSprite.getGlobalBounds().top - 2);
			
			
			playerTimer.restart();
			playerTool.setTextureRect(currentFrameRight);

		}
		else if ( playerFacing == Left) {
			currentFrameLeft.height = 5;
			currentFrameLeft.width = 2;
			currentFrameLeft.top = 52;
			currentFrameLeft.left = 3;
			playerSprite.setTextureRect(IntRect(10, 42, 10, 10));
			playerTool.setPosition(playerSprite.getGlobalBounds().left + 1, playerSprite.getGlobalBounds().top - 2);

			
			playerTimer.restart();
			playerTool.setTextureRect(currentFrameLeft);

		}


	}
	else(playerTool.setTextureRect(IntRect(6, 52, 1, 1)));
	
}

void Player::updatePlayerAttack()
{
	updatePlayerAttackRect();
	
}

void Player::updatePlayerAttackRect()
{
	playerAttackRect.left = playerSprite.getPosition().x - 10;
	playerAttackRect.top = playerSprite.getPosition().y;
	
}



void Player::updPlayer(float deltaTime, vector<Object*> objectVector)
{
	updateAction(objectVector);
	updateCollision(objectVector);
	updateMovement(deltaTime);
    updateAnimation();
	updatePlayerAttack();
	keepPlayerAsViewCenter();
	updateHeal();
	
}

void Player::rendPlayer(RenderTarget& target)
{
	target.draw(playerSprite);
	target.draw(playerTool);
}

View Player::getPlayerView()
{
	return playerView;
}

void Player::updateCollision(vector<Object*> objectVector)
{
	
	
	
	for (int i = 0; i < objectVector.size(); i++) {
		
		objectVector[i]->updateObjectBounds();
		updatePlayerBounds();
		

		
		
		

		if(objectVector[i]->getObjectBounds().intersects(playerBounds) && objectVector[i]->objectCollision == true) {
			
			if (playerBounds.left < objectVector[i]->getObjectBounds().left
				&& playerBounds.left + playerBounds.width < objectVector[i]->getObjectBounds().left + objectVector[i]->getObjectBounds().width
				&& playerBounds.top < objectVector[i]->getObjectBounds().top + objectVector[i]->getObjectBounds().height
				&& playerBounds.top + playerBounds.height > objectVector[i]->getObjectBounds().top) {
				playerSprite.setPosition(objectVector[i]->getObjectBounds().left - playerBounds.width, playerSprite.getPosition().y);
				rCollision = true;
				
		        }
			
			else if (playerBounds.left > objectVector[i]->getObjectBounds().left
				&& playerBounds.left + playerBounds.width > objectVector[i]->getObjectBounds().left + objectVector[i]->getObjectBounds().width
				&& playerBounds.top < objectVector[i]->getObjectBounds().top + objectVector[i]->getObjectBounds().height
				&& playerBounds.top + playerBounds.height > objectVector[i]->getObjectBounds().top) {
				playerSprite.setPosition(objectVector[i]->getObjectBounds().left + objectVector[i]->getObjectBounds().width, playerSprite.getPosition().y);
				lCollision = true;}

		    if (playerBounds.top < objectVector[i]->getObjectBounds().top
				&& playerBounds.top + playerBounds.height < objectVector[i]->getObjectBounds().top + objectVector[i]->getObjectBounds().height
				&& playerBounds.left < objectVector[i]->getObjectBounds().left + objectVector[i]->getObjectBounds().width
				&& playerBounds.left + playerBounds.width > objectVector[i]->getObjectBounds().left) {
				playerSprite.setPosition(playerSprite.getPosition().x, objectVector[i]->getObjectBounds().top - playerBounds.height);
		
				bCollision = true;
	
				
				
				
				

			}
			else if (playerBounds.top > objectVector[i]->getObjectBounds().top
				&& playerBounds.top + playerBounds.height > objectVector[i]->getObjectBounds().top + objectVector[i]->getObjectBounds().height
				&& playerBounds.left < objectVector[i]->getObjectBounds().left + objectVector[i]->getObjectBounds().width
				&& playerBounds.left + playerBounds.width > objectVector[i]->getObjectBounds().left) {
				playerSprite.setPosition(playerSprite.getPosition().x, objectVector[i]->getObjectBounds().top + objectVector[i]->getObjectBounds().height);
		
				tCollision = true;
			}
			
			
	

		}
		
		else {
			rCollision = false;
			lCollision = false;
			bCollision = false;
			tCollision = false;
			
			
			
		
		}
	}


}

FloatRect Player::getPlayerBounds()
{
	return playerBounds;
}

void Player::takeDamage(int damageDelt)

{
	if (playerFacing == Left) {
		playerSprite.setTextureRect(IntRect(30, 42, 10, 10));
	}
	if (playerFacing == Right) {
		playerSprite.setTextureRect(IntRect(20, 42, 10, 10));
	}
	health -= damageDelt;
}

FloatRect Player::getPlayerAttckRect()
{
	return playerAttackRect;
}

bool Player::getIsPlayerAttacking()
{
	return isAttacking;
}

Player::facing Player::getPlayerFacing()
{
	return playerFacing;
}

int Player::getplayerHealth()
{
	return health;
}

bool Player::getIsReadToHeal()
{
	return isReadyToHeal;
}



void Player::updateHeal()
{
	if (playerHeal.getElapsedTime().asSeconds() >= 15) {
		isReadyToHeal = true;
	}
	if (isReadyToHeal == true && Keyboard::isKeyPressed(Keyboard::H)) {
		cout << "heal" << endl;
		health += 10;
		playerHeal.restart();
		isReadyToHeal = false;
	}
	if (health > 20) {
		health = 20;
	}
}

void Player::initPlayerTexture()
{
	if (!playerTexture.loadFromFile("Textures/worldSheet.png")) { cout << "No player texture found" << endl;}

}

void Player::initPlayerSprite()
{
	playerSprite.setTexture(playerTexture);
	playerSprite.setTextureRect(IntRect(20, 32, 10, 10));
	playerTool.setTexture(playerTexture);
}

void Player::initPlayerView()
{
		playerView.setCenter((playerSprite.getPosition().x + 5), (playerSprite.getPosition().y + 5));
		playerView.setSize((VideoMode::getDesktopMode().width / 5.f),( VideoMode::getDesktopMode().height / 5.f));

}

void Player::keepPlayerAsViewCenter()
{
	playerView.setCenter(playerSprite.getPosition().x+8, playerSprite.getPosition().y + 8);
}

void Player::updatePlayerBounds()
{
	playerBounds = playerSprite.getGlobalBounds();

}



	