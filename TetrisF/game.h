#pragma once

#include "gameConfig.h"
#include "board.h"
#include "piece.h"
#include "general.h"
#include "player.h"



class game
{
public:

	void runGame(bool colorMode, int gameMode ,int level = 0); // gameMode: 1- H vs H, 2- C vs C, 3- H vs C 

    void run(player& player1, player& player2, bool colorMode,int level);

	Piece newPieceToBoard(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X,bool colorMode);

	bool checkIfEnd(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH]); //checking if game is end

	bool checkRows(int(&check)[board::GAME_HEIGHT], int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int PLAYER_MIN_X, bool colorMode);
	
	void deleteRow(int row, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X, bool colorMode);

	void menu(bool newGame);

	void printBoardAfterPause(board& b, int PLAYER_MIN_X, bool colorMode);

	void winnerMessage( int PLAYER_MIN_X);

	void bombExplosion(Piece& p, player& p1, player& p2, int PLAYER_MIN_X, bool colorMode);

};

