#pragma once

//board calss keep all board ditails for a certain player
class board
{

public:

	//Dimensions of the board
	static constexpr int GAME_WIDTH = 12;
	static constexpr int GAME_HEIGHT = 18;

	//Starting point of the players board
	static constexpr int MIN_Y = 5;

	//Game Board
	int BOARD[GAME_HEIGHT][GAME_WIDTH];
	
	//An array for checking how many parts in each row, so that we know when the row is full and needs to be deleted
	int CHECK[GAME_HEIGHT];

	//The score is calculated according to the number of pieces that entered the board for each player - 4 points for piece
	int score;

	//Updates player score and displays on screen 
	void updateScore(int PLAYER_MIN_X, int addPoints = 0);

	//Initialize a new board
	void initBoard(int PLAYER_MIN_X);
	
	//Prints empty board
	void printEmptyBoard(int PLAYER_MIN_X);

};

