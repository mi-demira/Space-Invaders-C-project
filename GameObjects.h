#pragma once
#include "Graphics.h" //the class uses Colors type

//declarations of class GameObjects
class GameObjects 
{
public:
	GameObjects(); //default constructor
	GameObjects(int x, int y, const char * symbol, COLORS color); //initializing consturctor
	GameObjects(GameObjects& other); //copy consturctor
	GameObjects(GameObjects&& other)noexcept; //move constructor
	GameObjects& operator=(const GameObjects& other)noexcept; //move assigment 

	virtual ~GameObjects(); //destructor, virtual because it is a base class for Player, Enemy (1,2,3) and Bullets

	//setters and getters
	void SetX(int x);
	int GetX()const;
	void SetY(int y);
	int GetY()const;
	void SetColor(COLORS color);
	COLORS GetColor()const;
	void SetSymbol(char * symbol);
	char*  GetSymbol()const;

	//pure virtual function so they need to be override, this makes GameObjects abstract class
	virtual void update() = 0;
	virtual void render() const; 

protected:
	int x, y; //coordiantes
	char * symbol; //pointer to symbol so each object has different symbol
	COLORS color; //color of object
};
