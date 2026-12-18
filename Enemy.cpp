#include <iostream>
#include "Enemy.h"
#include "GameObjects.h"
#include "ScreenParameters.h"
using namespace std;

Enemy::Enemy() //default
{
	direction = 0;
}

Enemy::Enemy(int x, int y,const char * symbol, COLORS color, int direction):GameObjects(x, y, symbol, color) //initializing (podavane kato string na symbol)
{
	this->direction = direction;
}

Enemy::Enemy(Enemy& other) : GameObjects(other) // copy
{
	direction = other.direction;
}

Enemy::Enemy(Enemy&& other)noexcept : GameObjects(std::move(other)) //move
{
	direction = other.direction;
	other.direction = 0;
}

Enemy& Enemy:: operator=(const Enemy& other)noexcept //move assigment
{
	if (this != &other)
	{
		GameObjects::operator=(other); //copy the base part
		direction = other.direction;
	}
	return *this;
}

Enemy& Enemy::operator=(Enemy&& other) noexcept 
{
	if (this != &other) {
		GameObjects::operator=(move(other)); //moves the base part
		direction = other.direction;
		other.direction = 0;
	}
	return *this;
}



void Enemy::SetDirection(int direction)
{
	this->direction = direction;
}

int Enemy::GetDirection()
{
	return direction;
}

void Enemy::update() 
{
	x += direction;

	if (x <= 0 || x >= SCREEN_WIDTH - 1) //changes the direction of the enemies once it reaches screen limits
	{
		direction = -direction; 
	}
}

void Enemy::render()const
{
	GameObjects::render();
}

vector<Bullet*> Enemy::shoot()
{
	return { new Bullet(GetX(), GetY() + 1, +1) };
}

vector<Bullet*> Enemy1::Enemy1shoot()
{
	return { new Bullet(GetX(), GetY() + 1, +1) };
}

vector<Bullet*> Enemy2::Enemy2shoot()
{
	return { new Bullet(GetX(), GetY() + 2, +2) };
}

vector<Bullet*> Enemy3::Enemy3shoot()
{
	return { new Bullet(GetX(), GetY() + 3, +3) };
}


