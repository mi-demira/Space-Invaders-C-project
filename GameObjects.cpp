#include <iostream>
#include "GameObjects.h"
#include "ScreenParameters.h"
#include "ConsoleUtils.h"
using namespace std;

GameObjects::GameObjects() //default constructor
{
	x = 0;
	y = 0;
	symbol = nullptr;
	color = COLORS::BLACK;
}

GameObjects::GameObjects(int x, int y, const char * sym, COLORS color) //konstruktor s parametri
{
	this->x = x;
	this->y = y;
	symbol = new char[strlen(sym) + 1];
	strcpy(symbol, sym);
	this->color = color;
}

GameObjects::GameObjects(GameObjects& other) //copy constructor
{
	x = other.x;
	y = other.y;
	color = other.color;
	if (other.symbol)
	{
		symbol = new char[strlen(other.symbol) + 1]; //deep copy
		strcpy(symbol, other.symbol);
	}
	else
	{
		symbol = nullptr;
	}
}

GameObjects::GameObjects(GameObjects&& other)noexcept //move constructor
{
	x = other.x;
	y = other.y;
	color = other.color;
	symbol = other.symbol; //transfering ownership of resourses
	other.symbol = nullptr; 
	
}

GameObjects& GameObjects::operator=(const GameObjects& other)noexcept //move assigment 
{
	if (this != &other)
	{
		delete[] symbol;
		x = other.x;
		y = other.y;
		color = other.color;
		if (other.symbol)
		{
			symbol = new char[strlen(other.symbol) + 1];
			strcpy(symbol, other.symbol);
		}
		else
		{
			symbol = nullptr;
		}
	}
	return *this;
}

 GameObjects ::~GameObjects() //destructor
{
	delete[]symbol;
}

void GameObjects::SetX(int x)
{
	this->x = x;
}

void GameObjects::SetY(int y)
{
	 this->y = y;
}

void GameObjects::SetColor(COLORS color)
{
	this->color = color;
}

void GameObjects::SetSymbol(char* symbol) //deep copy
{
	delete[] this->symbol;  
	this->symbol = new char[strlen(symbol) + 1]; 
	strcpy(this->symbol, symbol);  
}

int GameObjects::GetX()const
{
	return x;
}

int GameObjects::GetY()const
{
	return y;
}

COLORS GameObjects::GetColor()const
{
	return color;
}

char* GameObjects::GetSymbol()const
{
	return symbol;
}


void GameObjects::render()const
{
	if (symbol) //checking if the symbol is null
	{
		goToXY(x, y); //moves cursor to (x,y) coordiantes on console
		draw_char(symbol[0], x, y, color, BLACK); // Output the symbol if it's not nullptr
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE); 
		COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) }; //COORD struct
		SetConsoleCursorPosition(hOut, pos); //moving cursor to the position
	
	}
}



