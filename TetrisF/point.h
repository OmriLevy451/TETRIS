#pragma once

#include "gameConfig.h"
#include "general.h"
#include "board.h"

class Point
{
	int x;
	int y;
	int diff_x;
	int diff_y;
	
public:

	int getY();

	int getX();

	void setY(int newY);
	
	void init( int y, int x);
	
	void draw(char ch, int backcolor, int PLAYER_MIN_X);
	
	void move(int key, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH]);

	bool checkMove(Point& dest, int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int PLAYER_MIN_X);
	
	void updatePointInBoard(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH],int type);
	
	Point calDist(Point& middlepoint, Point& Currpoint);

	Point ClockCalDist(Point& middlepoint, Point& Currpoint);

	void moveCPUX(int key, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH]);
};
