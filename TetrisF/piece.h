#pragma once

#include "point.h"


class Piece
{

private:
	Point piece[4]; // 4 point positions
	int type; // 1-8
	char ch;  
	int backgroundcolor;

public:

	void init(const Point& middlePoint, char ch, int type, int PLAYER_MIN_X);
	bool moveP1(Piece& p,  int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X, bool colorMode);
	bool moveP2(Piece& p, int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X, bool colorMode);
	bool moveCPU(Piece& p, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X, bool colorMode, int difficulty);

	void getInstructions(static int Instructions[], Piece& p, int PLAYER_MIN_X, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int difficulty);
	int GENERALDrop(Piece& loc, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X);
	bool GENERALrotate(Piece& loc, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int type, int PLAYER_MIN_X);
	bool BestMoveCPU(static int Instructions[], Piece& p, int PLAYER_MIN_X, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int difficulty, int& Hcounter, int currX, int currR, int LR);
	bool checkDelLine(Piece& p, int PLAYER_MIN_X, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT]);
	float FindMaxYAVG();
	void movePieceCPU(int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH]);
	void Bounce(int bounce);
	bool checkPiece(int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH],int PLAYER_MIN_X);
	void updatePieceInBoard(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int type);
	int getType();
	void updateCheck(int(&check)[board::GAME_HEIGHT]);
	bool Drop(Piece& loc, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X,bool colorMode);
	void deletePiece(int PLAYER_MIN_X);
	void movePiece(int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH]);
	void drawBack(int PLAYER_MIN_X, bool colorMode);
	bool MAXrotate(Piece& loc, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int type, int PLAYER_MIN_X, int CorCC, bool colorMode);
	Point FindMaxY();
	void bombExplosion(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int PLAYER_MIN_X, bool colorMode);



	void copyArr(int InstructionsPlayer1[], int InstructionsPlayer2[], int Instructions[], int PLAYER_MIN_X);
};





