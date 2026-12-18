#include <iostream>
#include "Player.h"
#include "GameObjects.h"
#include "ScreenParameters.h"
#include "Bullet.h";
using namespace std;

// automaticly calls the GameObjects class default constructor
Player::Player()//default
{	
	lives = 0;
	score = 0;
}

Player::Player(int x, int y, int lives, int score):GameObjects(x ,y , "#", COLORS::PINK) //initializing, calling base class and giving parameters
{
	
	this->lives = lives;
	this->score = score;
}

Player::Player(Player& other) : GameObjects(other) //copy
{
	lives = other.lives;
	score = other.score;
}

Player::Player(Player&& other)noexcept : GameObjects(std::move(other)) //move
{
	lives = other.lives;
	score = other.score;
}

Player& Player:: operator=(const Player& other)noexcept //move assingment
{
	
	if (this != &other)
	{
		GameObjects::operator=(other);
		lives = other.lives;
		score = other.score;
	}
	return *this;
}


Player& Player::operator+(int points)
{
	score += points;
	return *this;
}


Player& Player::operator-(int points)
{
	score -= points;
	return *this;
}

int Player::GetLives()const 
{
	return lives;
}

int Player::GetScore()const
{
	return score;
}

void Player::SetLives(int lives)
{
	this->lives = lives;
}

void Player::SetScore(int score)
{
	this-> score = score;
}

void Player::render()const  //calling the function from GameObjects
{
	GameObjects::render();
}

void Player::moveLeft()
{
	if (x > 2) //za da ne otiva v bordera
	{
		x-=2;
	}
}

void Player::moveRight() 
{
	if (x+2 < SCREEN_WIDTH) //za da ne otiva v bordera
	{
		x+=2;
	}
}

