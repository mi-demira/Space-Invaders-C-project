#pragma once
#include "GameObjects.h"
#include "Graphics.h"
#include "Bullet.h"

class Player : public GameObjects
{
public:
	Player(); //default constructor
	Player(int x, int y, int lives, int score); //initializing constructor
	Player(Player& other); //copy constructor
	Player(Player&& other)noexcept; //move constructor
	Player& operator=(const Player& other)noexcept; //move assigment constructor
	~Player() = default; //it isnt needed because we dont have dynamic resourses, but its in the big 5 rule


	//overload of operators
    Player& operator+(int points); //we dont make a new object, we modify the one we have
	Player& operator-(int points);

	void update() {}; // premahvane na abstraktnosta 
	void render() const override; 

	void moveLeft();
	void moveRight();
	

	//settters and getters
	int GetLives() const;
	int GetScore() const;

	void SetLives(int l);
	void SetScore(int s);

private:
	int lives;
	int score;
};
