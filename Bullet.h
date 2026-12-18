#pragma once
#include <iostream>
#include "GameObjects.h"

class Bullet : public GameObjects
{
public:
	Bullet(); //default
	Bullet(int x, int y, int direction); //initializing
	Bullet(Bullet & other); //copy
	Bullet(Bullet&& other)noexcept; //move
	Bullet& operator=(const Bullet& other)noexcept; //move assigment
	~Bullet() = default; //big 5 rule

	//setters and getters
	int GetDirection()const;
	void SetDirection(int direction);

	void update()override;
	void render()const override;
		
private:
	int direction;
};
