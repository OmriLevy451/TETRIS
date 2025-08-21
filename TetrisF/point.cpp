#include "point.h"
#include <cmath>
#include <iostream>
#include <Windows.h>

using namespace std;

void Point::init (int y, int x)
{
	this->x = x;
	this->y = y;
	diff_x = 0;
	diff_y = 1;
}

void Point::draw(char ch, int backcolor, int PLAYER_MIN_X)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), backcolor);
	gotoxy(x + PLAYER_MIN_X -1 , y + board::MIN_Y-1 );
	cout << ch;
}

void Point::move(int key, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH])
{

	if (((GameConfig::eKeysPlayer1)key == GameConfig::eKeysPlayer1::LEFT || (GameConfig::eKeysPlayer2)key == GameConfig::eKeysPlayer2::LEFT))
	{
		x--;

	}

	if (((GameConfig::eKeysPlayer1)key == GameConfig::eKeysPlayer1::RIGHT) || ((GameConfig::eKeysPlayer2)key == GameConfig::eKeysPlayer2::RIGHT))
	{
		x++;
	}

	if((y+diff_y)>board::GAME_HEIGHT) //Stop at bottom of game.
		y = y;
	else
		y += diff_y; //If not at bottom. Continue.
}


bool Point::checkMove(Point& dest, int direction,int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int PLAYER_MIN_X) //Send the destination to this function AFTER the keystroke. 
{
	Point temp; //Create a projection of the destination. Allow the move action if ALL POINTS OF THE PIECE CAN MOVE.
	temp = dest;


	if (((GameConfig::eKeysPlayer1)direction == GameConfig::eKeysPlayer1::LEFT|| (GameConfig::eKeysPlayer2)direction == GameConfig::eKeysPlayer2::LEFT))
	{
		--temp.x;

	}

	if(((GameConfig::eKeysPlayer1)direction== GameConfig::eKeysPlayer1::RIGHT)|| ((GameConfig::eKeysPlayer2)direction == GameConfig::eKeysPlayer2::RIGHT))
	{
		++temp.x;
	}


	if ((PLAYER_MIN_X +temp.x) > PLAYER_MIN_X + board::GAME_WIDTH)//if reacher right border
		return false;
	if ((PLAYER_MIN_X +temp.x) < PLAYER_MIN_X +1)//if reaches left border
		return false;
	if (temp.y == board::GAME_HEIGHT) //if reaches bottom.
	{
		return false;
	}
	
	if (board[temp.y][temp.x - 1] != 0)//if another placed block is below.
		return false;
	
	//^^^^ THIS PART IS TO STOP A piece from moving if there is another piece below. Stop a block when it lands on another block. 

	return true;
}

void Point::updatePointInBoard(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH],int type)
{

	board[this->y - 1][this->x - 1] = type + 1;
	
}

int Point::getY()
{
	return Point::y;
}

Point Point::calDist(Point& middlepoint, Point& Currpoint)//Usually calculates the coordinates of a rotation. COUNTERCLOCKWISE.
{
	int Xdiff, Ydiff;

	Xdiff = Currpoint.x - middlepoint.x;

	Ydiff = Currpoint.y - middlepoint.y;


	y = middlepoint.y + (Xdiff);
	x = middlepoint.x - (Ydiff);

	
	return *this;
}

Point Point::ClockCalDist(Point& middlepoint, Point& Currpoint)//Usually calculates the coordinates of a rotation. CLOCKWISE.
{
	int Xdiff, Ydiff;

	Xdiff = Currpoint.x - middlepoint.x;

	Ydiff = Currpoint.y - middlepoint.y;


	y = middlepoint.y - (Xdiff);
	x = middlepoint.x + (Ydiff);


	return *this;
}

int Point::getX()
{
	return Point::x;
}

void Point::moveCPUX(int key, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH])
{

	if (((GameConfig::eKeysPlayer1)key == GameConfig::eKeysPlayer1::LEFT
		|| (GameConfig::eKeysPlayer2)key == GameConfig::eKeysPlayer2::LEFT)
		|| (GameConfig::eKeysGeneral)key == GameConfig::eKeysGeneral::LEFT)
	{
		x--;

	}

	if (((GameConfig::eKeysPlayer1)key == GameConfig::eKeysPlayer1::RIGHT)
		|| ((GameConfig::eKeysPlayer2)key == GameConfig::eKeysPlayer2::RIGHT)
		|| (GameConfig::eKeysGeneral)key == GameConfig::eKeysGeneral::RIGHT)
	{
		x++;
	}
}

void Point::setY(int newY)
{
	this->y = newY;
	return;
}
