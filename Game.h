#pragma once
#include "GameObjects.h"
#include "Enemy.h"
#include "Player.h"
#include "Bullet.h"
#include "Player.h"
#include <vector>
class Game
{
public:
	Game(); //default constructor
	

	void initializeEnemies();
	void shoot(); 
	void enemyShoot();

	void input(char key);
	void update();
	void checkCollisions();
	void render()const;
	void run();


private:
	Player player;
	vector<GameObjects*> enemies;
	vector<GameObjects*> bullets;
	int score;
	int level;
	bool running;
	char key;

};
