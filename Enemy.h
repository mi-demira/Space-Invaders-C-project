#pragma once
#include <iostream>
#include "GameObjects.h"
#include "Bullet.h"
#include <vector>
using namespace std;

class Enemy : public GameObjects
{
public:
	Enemy(); // Default constructor
	Enemy(int x, int y, const char * symbol, COLORS color, int direction); // Initialization constructor
	Enemy(Enemy& other); // Copy constructor
	Enemy(Enemy&& other) noexcept; // Move constructor
	Enemy& operator=(const Enemy& other)noexcept; // Copy assignment operator
	Enemy& operator=(Enemy&& other) noexcept; // Move assignment operator
	virtual ~Enemy() = default; //big 5 rule

	//overriding the logic of the virtual funcs of GameObjects
	void update()override; 
	void render()const override;

	virtual vector<Bullet*> shoot(); //shoot method for the diferent enemy types

	//setter and getter
	void SetDirection(int direction);
	int GetDirection();
	
protected:
	int direction;
};

//different type of enemies
class Enemy1 : public Enemy
{
public:
	Enemy1(int x, int y) : Enemy(x, y, "x", COLORS::RED, 1)
	{};
	vector<Bullet*> Enemy1shoot();

};

class Enemy2 : public Enemy
{
public:
	Enemy2(int x, int y) :Enemy(x, y, "o", COLORS::LIGHT_BLUE, 1)
	{};
	vector<Bullet*> Enemy2shoot();

};

class Enemy3 :public Enemy
{
public:
	Enemy3(int x, int y) :Enemy(x, y, "s", COLORS::YELLOW, 1)
	{};
	vector<Bullet*> Enemy3shoot();

};

