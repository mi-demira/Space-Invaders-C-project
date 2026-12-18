#include <iostream>
#include "Bullet.h"
#include "GameObjects.h"
using namespace std;


Bullet::Bullet() //default
{
	direction = 0;
}

Bullet::Bullet(int x, int y, int direction) : GameObjects(x, y, "0", COLORS::PURPLE) //initializing
{

	this->direction = direction;
}

Bullet::Bullet(Bullet& other): GameObjects(other) //copy
{
	direction = other.direction;
}

Bullet::Bullet(Bullet&& other)noexcept: GameObjects(std::move(other))//move 
{
	direction = other.direction;
}

Bullet& Bullet:: operator=(const Bullet& other) noexcept
{
	if (this != &other)
	{
		direction = other.direction;
	}
	return *this;
}

int Bullet::GetDirection()const
{
	return direction;
}

void Bullet::SetDirection(int direction)
{
	direction = direction;
}

void Bullet::update()
{
	if (y > 0) 
	{
		y += direction;
	}
}

void Bullet::render()const
{
	if (symbol && y > 0)
	{ 
		GameObjects::render();
		
	}
}

