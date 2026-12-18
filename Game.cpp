#include "Game.h"
#include "Player.h"
#include "Graphics.h"
#include "GameObjects.h"
#include "ScreenParameters.h"
#include <conio.h>
#include <thread>
#include <iomanip> //setw library
#ifdef _WIN32
#include <windows.h>

void clearScreen()
{
	COORD topLeft = { 0, 0 };
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO screen;
	DWORD written;

	GetConsoleScreenBufferInfo(hConsole, &screen);
	FillConsoleOutputCharacterA(
		hConsole, ' ', screen.dwSize.X * screen.dwSize.Y, topLeft, &written);
	FillConsoleOutputAttribute(
		hConsole, screen.wAttributes, screen.dwSize.X * screen.dwSize.Y, topLeft, &written);
	SetConsoleCursorPosition(hConsole, topLeft);
}
#endif

Game::Game() : player(10, 20, 3, 0), level(1), running(true), score(0), key(' ')
{}

void Game::initializeEnemies()
{
	enemies.clear(); //clears old enemies

	const int rows = 2;
	const int cols = 5;

	for (int row = 0; row < rows; row++)
	{
		for (int col = 0; col < cols; col++)
		{
			int x = col * 5; //horizontalno prez 5 
			int y = 3 + row * 2; //vertikalno prez 3

			//adding enemies in the vector coresponding to the level
			if (level == 1)
				enemies.push_back(new Enemy1(x, y));
			else if (level == 2)
				enemies.push_back(new Enemy2(x, y));
			else if (level == 3)
				enemies.push_back(new Enemy3(x, y));
		}
	}
}


void Game::shoot()
{
	bullets.push_back(new Bullet(player.GetX(), player.GetY() -1,-1)); // -1, -1 so it doesnt overlap with the player
}


void Game::enemyShoot()
{
	static int timer[3] = {0}; //promenlivata se suzdava samo vednuj, a ne pri wsqko izvikvane, zapazva stoinost mejdu izvikvaniq

	timer[0]++; timer[1]++; timer[2]++;

	for (GameObjects* obj : enemies) //iterira prez vsichki ukazateli v enemies vector
	{
		Enemy* shooter = dynamic_cast<Enemy*>(obj); //proverka dali obj e enemy 
		if (!shooter || shooter->GetY() != 5) continue; //proverka za nullptr 

		int type = -1; //nepoznat tip 
		if (dynamic_cast<Enemy1*>(shooter)) type = 0;
		else if (dynamic_cast<Enemy2*>(shooter)) type = 1;
		else if (dynamic_cast<Enemy3*>(shooter)) type = 2;

		const int shootRate[] = { 20, 10, 5 }; //opredelq kolko kadura se izchakvat predi sledvashta strelba
		if (type != -1 && timer[type] >= shootRate[type]) 
		{
			bullets.push_back(new Bullet(shooter->GetX(), shooter->GetY() + 1, 1));
		}
	}

	for (int i = 0; i < 3; ++i) 
		if (timer[i] >= (i == 0 ? 20 : (i == 1 ? 10 : 5))) //proverka za taimerite
			timer[i] = 0; //nulirane na taimer za da moje da broi iteracii otnovo
}

   

void Game::input(char key)
{
	if (key == 'a')
	{
		player.moveLeft();
	}
	else if (key == 'd')
	{
		player.moveRight();
	}
	else if (key == ' ')
	{
		shoot();
	}
	
}

void Game::update()
{
	
	for (GameObjects* b : bullets)
	{
		b->update();
	}

	vector<GameObjects*> bulletsToKeep;

	const int minX = 1;
	const int maxX = SCREEN_WIDTH; 
	const int minY = 1;                
	const int maxY = SCREEN_HEIGHT; 

	for (GameObjects* b : bullets)
	{
		int x = b->GetX();
		int y = b->GetY();

		
		if (x < minX || x > maxX) //iztrivane na kurshumi pri stigane na granici
		{
			delete b;
			continue;
		}

		
		if (y < minY || y > maxY)
		{
			delete b;
			continue;
		}

		bulletsToKeep.push_back(b); //zapazvane na kurshumite koito ne sa stignali granicite
	}

	bullets = move(bulletsToKeep); //premestvane na ostanalite bullets

	
	for (GameObjects* e : enemies)
	{
		e->update();
	}

	
	checkCollisions();
}

void Game::checkCollisions()
{
	vector<GameObjects*> remainingEnemies;
	vector<GameObjects*> bulletsToRemove;


	for (auto* enemy : enemies) //for every enemy
	{
		bool isHit = false;
		for (auto* bullet : bullets) //itteration prez every bullet
		{
			if (bullet->GetX() == enemy->GetX() && bullet->GetY() == enemy->GetY())
			{
				if (dynamic_cast<Enemy1*>(enemy)) //ako e pointer kum obekt enemy1
				{
					score += 10;
				}
				else if (dynamic_cast<Enemy2*>(enemy))
				{
					score += 20;
				}
				else if (dynamic_cast<Enemy3*>(enemy))
				{
					score += 30;
				}
				
				isHit = true;
				bulletsToRemove.push_back(bullet); 
				break;
			}
		}

		if (!isHit) //if not hit
			remainingEnemies.push_back(enemy);
		else
			delete enemy;
	}

	
	for (auto* bullet : bullets) //iteraciq vsichki kurshumi 
	{
		Bullet* enemyBullet = dynamic_cast<Bullet*>(bullet); //vrushta ukazatel kum jelaniqt tip, ako proverkata mine uspeshno

		if (enemyBullet && enemyBullet->GetDirection() == 1 &&
			bullet->GetX() == player.GetX() && bullet->GetY() == player.GetY()) //ako kurshuma e ot tip vrag  i na koordinatite na igracha
		{
			player.SetLives(player.GetLives() - 1);  
			bulletsToRemove.push_back(bullet);       
		}
	}

	
	for (GameObjects* bullet : bulletsToRemove) 
	{
		auto it = std::find(bullets.begin(), bullets.end(), bullet); //chrez "auto" kompilatora sam razbira che it e vector<GameObjects*>
		//ako nameri suvpadenie, vrushta iterator
		if (it != bullets.end()) //ako e nameren
		{
			delete* it;
			bullets.erase(it); //premahva elementa ot vectora na poziciq it
		}
	}

	enemies = move(remainingEnemies); //moving remaning enemies in enemies vector
}

void moveCursorToTop()
{
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { 0, 0 };
	SetConsoleCursorPosition(hOut, pos);
}

void Game::render() const
{

	clearScreen();      
	cout << "Score: " << score
		<< " | Lives: " << player.GetLives()
		<< " | Level: " << level << "\n\n";

	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos;

	// Draw bottom border
	pos.Y = SCREEN_HEIGHT;
	for (int x = 0; x <= SCREEN_WIDTH; ++x)
	{
		pos.X = x;
		SetConsoleCursorPosition(hConsole, pos);
		std::cout << "-";
	}

	// Draw left and right borders
	for (int y = 1; y < SCREEN_HEIGHT; ++y)
	{
		pos.X = 0;
		pos.Y = y;
		SetConsoleCursorPosition(hConsole, pos);
		std::cout << "|";

		pos.X = SCREEN_WIDTH;
		SetConsoleCursorPosition(hConsole, pos);
		std::cout << "|";
	}


	// Render player (polimorfizum)
	player.render();

	// Render bullets
	for (GameObjects* bullet : bullets)
	{        
		bullet->render();
	}

	// Render enemies
	for (GameObjects* enemy : enemies)
	{
		enemy->render(); // Uses Enemy::render()
	}

	cout<<flush;
}

void Game::run()
{
	initializeEnemies();

	while (running)
	{
		if (_kbhit())
		{
			char key = _getch();
			input(key);
		}
		update();
		enemyShoot();
		render();  
		moveCursorToTop();
		std::this_thread::sleep_for(std::chrono::milliseconds(120));

		
		if (enemies.empty())//ako sa unishtojeni vsichki vragove
		{
			if (level == 1 && score >= 200)
			{
				level++;
				player.SetLives(player.GetLives() + 1);
				initializeEnemies();
			}
			else if (level == 2 && score >= 500)
			{
				level++;
				player.SetLives(player.GetLives() + 1);
				initializeEnemies();
			}
			else if (level == 1 || level == 2)
			{
				initializeEnemies();
			}
		}

		if (player.GetLives() <= 0)
		{
			cout << setw(40); //centrirane na teksta
			cout << "Game Over!\n";
			running = false;
		}
		else if (enemies.empty() && level == 3)
		{
			cout << setw(40);
			cout << "You Win!\n";
			running = false;
		}
	}
}
