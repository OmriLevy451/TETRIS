#pragma once

#include "board.h"
#include "general.h"
#include "gameConfig.h"

#include <Windows.h>
#include <iostream>
using namespace std;

//Initialize a new board
void board::initBoard(int PLAYER_MIN_X)
{
	printEmptyBoard(PLAYER_MIN_X);

	for (int i = 0; i < GAME_HEIGHT; i++)
	{
		for (int j = 0; j < GAME_WIDTH; j++)
		{
			this->BOARD[i][j] = 0;
		}
	}

	for (int i = 0; i < GAME_HEIGHT; i++)
	{
		this->CHECK[i] = 0;
	}
	score = 0;
	updateScore(PLAYER_MIN_X);
}

//Updates player score and displays on screen 
void board::updateScore(int PLAYER_MIN_X,int addPoints)
{
	
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), GameConfig::COLORS[0]);

	score += addPoints;
	gotoxy(PLAYER_MIN_X, board::GAME_HEIGHT + board::MIN_Y + 2);
	cout << "score: " << score;

}

//Prints empty board
void board::printEmptyBoard(int PLAYER_MIN_X)
{
	for (int col = PLAYER_MIN_X; col < board::GAME_WIDTH + PLAYER_MIN_X; col++)
	{

		gotoxy(col, board::GAME_HEIGHT + board::MIN_Y);
		cout << "-";
	}

	for (int row = board::MIN_Y - 1; row <= board::GAME_HEIGHT + board::MIN_Y; row++)
	{
		gotoxy(PLAYER_MIN_X - 1, row);
		cout << "|";

		gotoxy(board::GAME_WIDTH + PLAYER_MIN_X, row);
		cout << "|";
	}
}
