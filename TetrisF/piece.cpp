
#include "piece.h"

void Piece::init(const Point& middlePoint, char ch, int type, int PLAYER_MIN_X)
{
	this->ch = ch;
	this->backgroundcolor = GameConfig::COLORS[type + 1];
	this->type = type;

	piece[0] = middlePoint;

	//Initializes shape types
	if (type == 0) //Square
	{
		piece[1].init(0, 5);
		piece[2].init(1, 5);
		piece[3].init(0, 6);
	}
	if (type == 1) // T 
	{
		piece[1].init(1, 5);
		piece[2].init(1, 7);
		piece[3].init(0, 6);
	}
	if (type == 2) // ____
	{
		piece[1].init(1, 5);
		piece[2].init(1, 7);
		piece[3].init(1, 4);
	}
	if (type == 3) // L1
	{
		piece[1].init(1, 5);
		piece[2].init(1, 7);
		piece[3].init(0, 7);
	}
	if (type == 4) // L2
	{
		piece[1].init(1, 5);
		piece[2].init(1, 7);
		piece[3].init(0, 5);
	}
	if (type == 5) // S
	{
		piece[1].init(0, 7);
		piece[2].init(0, 6);
		piece[3].init(1, 5);
	}
	if (type == 6) // Z
	{
		piece[1].init(0, 5);
		piece[2].init(0, 6);
		piece[3].init(1, 7);
	}

	if (type == 7) // BOMB
	{
		piece[1] = middlePoint;
		piece[2] = middlePoint;
		piece[3] = middlePoint;
	}
}

bool Piece::moveP1(Piece& p, int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X, bool colorMode)
{
	bool Bool = true;

	if ((GameConfig::eKeysPlayer1)direction == GameConfig::eKeysPlayer1::LEFT || (GameConfig::eKeysPlayer1)direction == GameConfig::eKeysPlayer1::RIGHT)
	{
		if (checkPiece(direction, board, PLAYER_MIN_X)) //Check if the move is causing any unwanted collision. If not, allow the move to happen.
		{
			deletePiece(PLAYER_MIN_X); //First delete the piece from the screen.
			movePiece(direction, board);//Move the coordinates of the piece.
			drawBack(PLAYER_MIN_X, colorMode);//Draw the piece back to the board in the new position.
		}
	}

	else if (((GameConfig::eKeysPlayer1)direction == GameConfig::eKeysPlayer1::ROTATE_COUNTERCLOCKWISE || 
	     	(GameConfig::eKeysPlayer1)direction == GameConfig::eKeysPlayer1::ROTATE_CLOCKWISE))
	{
		if (!p.MAXrotate(p, board, type, PLAYER_MIN_X, direction,colorMode)) //A rotate function that recieves, both CLOCKWISE & COUNTERCLOCKWISE.
		{

			deletePiece(PLAYER_MIN_X);

			if (checkPiece(0, board, PLAYER_MIN_X))
			{
				movePiece(0, board);
			}
			else
			{
				Bool = false;
				updatePieceInBoard(board, p.type); //Update the 2d Array that keeps track of piece positions and colors.
				p.updateCheck(check);//Updates Check for deleteLine.
			}
			drawBack(PLAYER_MIN_X,   colorMode);
		}
	}
	else if (((GameConfig::eKeysPlayer1)direction == GameConfig::eKeysPlayer1::DROP))
	{
		p.Drop(p, board, check, PLAYER_MIN_X,colorMode); //Moves the piece down the board as much as possible.

				Bool = false;
				updatePieceInBoard(board, p.type);
				p.updateCheck(check);
	}

	else
	{
		deletePiece(PLAYER_MIN_X);

		if (checkPiece(0, board, PLAYER_MIN_X))
		{
			movePiece(0, board);
		}
		else
		{
			Bool = false;
			updatePieceInBoard(board, type);
			p.updateCheck(check);
		}
		drawBack(PLAYER_MIN_X,  colorMode);
	}
	return Bool;
}

//Same as MOVE for player 1.
bool Piece::moveP2(Piece& p, int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X, bool colorMode)
{
	bool Bool = true;

	if ((GameConfig::eKeysPlayer2)direction == GameConfig::eKeysPlayer2::LEFT || (GameConfig::eKeysPlayer2)direction == GameConfig::eKeysPlayer2::RIGHT)
	{
		if (checkPiece(direction, board, PLAYER_MIN_X))
		{
			deletePiece(PLAYER_MIN_X);
			movePiece(direction, board);
			drawBack(PLAYER_MIN_X, colorMode);
		}
	}
	else if (((GameConfig::eKeysPlayer2)direction == GameConfig::eKeysPlayer2::ROTATE_COUNTERCLOCKWISE ||
		(GameConfig::eKeysPlayer2)direction == GameConfig::eKeysPlayer2::ROTATE_CLOCKWISE))
	{
		if (!p.MAXrotate(p, board, type, PLAYER_MIN_X, direction,colorMode))
		{

			deletePiece(PLAYER_MIN_X);

			if (checkPiece(0, board, PLAYER_MIN_X))
			{
				movePiece(0, board);
			}
			else
			{
				Bool = false;
				updatePieceInBoard(board, p.type);
				p.updateCheck(check);
			}
			drawBack(PLAYER_MIN_X,  colorMode);
		
		}
	}
	else if ((GameConfig::eKeysPlayer2)direction == GameConfig::eKeysPlayer2::DROP)
	{
		p.Drop(p, board, check, PLAYER_MIN_X,colorMode);
		Bool = false;
		updatePieceInBoard(board,p.type);
		p.updateCheck(check);
	}
	else
	{
		deletePiece(PLAYER_MIN_X);

		if (checkPiece(0, board, PLAYER_MIN_X))
		{
			movePiece(0, board);
		}
		else
		{
			Bool = false;
			updatePieceInBoard(board, type);
			p.updateCheck(check);
		}
		drawBack(PLAYER_MIN_X,  colorMode);
	}
	return Bool;

}



bool Piece::moveCPU(Piece& p, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X, bool colorMode, int difficulty)
{
	char direction;
	//Calculate the best possible section of moves for a given piece when it spawns on the board.
	// 
	//give the piece instructions: how many moves left, right,rotate or down.
	// 
	//In order to keep the game moving, the function would move once then continue the game.
	//
	/*When we enter the function again, there is no need to RECALCULATE the path,
	we already have instructions so keep following them UNTILL all STATIC INT variables are 0*/
	//When all static int variables are 0 that means we have a new piece to the board, meaning we need to calculate another path.

	//IT MIGHT BE BETTER TO CALCULATE THE CPU MOVE DURING THE FUNCTION THAT PUTS THE PIECE TO THE BOARD IN THE FIRST PLACE.
	static int movesRotation = 0, movesLeft = 0, movesRight = 0, movesDown = 0, Instructions[4] = { 0,0,0,0 }; //0->Rotation, 1->Left, 2->Right, 3->Drop
	bool Bool = true;


	//We need to save each player's instructions between moves
	static int  InstructionsPlayer1[4] = { 0,0,0,0 }, InstructionsPlayer2[4] = { 0,0,0,0 };
    if (PLAYER_MIN_X == GameConfig::MIN_X_PLAYER_1)
		for (int i = 0; i < 4; i++)
			Instructions[i] = InstructionsPlayer1[i];
	else
		for (int i = 0; i < 4; i++)
			Instructions[i] = InstructionsPlayer2[i];


	if (Instructions[0] == 0 && Instructions[1] == 0 && Instructions[2] == 0 && Instructions[3] == 0)
	{
		getInstructions(Instructions, p, PLAYER_MIN_X, board, check, difficulty); //Should update Instructions array.
	}

	if (Instructions[0] > 0) //Rotate
	{
		direction = 's';
		p.MAXrotate(p, board, p.getType(), PLAYER_MIN_X, direction, colorMode);


		deletePiece(PLAYER_MIN_X);

		if (checkPiece(0, board, PLAYER_MIN_X))
		{
			movePiece(0, board);
		}
		else
		{
			Bool = false;
			updatePieceInBoard(board, p.getType());
			p.updateCheck(check);
		}
		drawBack(PLAYER_MIN_X, colorMode);
		Instructions[0]--;

		copyArr(InstructionsPlayer1, InstructionsPlayer2, Instructions, PLAYER_MIN_X);

		return true;
	}

	if (Instructions[1] > 0) //Left
	{
		direction = 'a';
		if (checkPiece(direction, board, PLAYER_MIN_X))
		{
			deletePiece(PLAYER_MIN_X);
			movePiece(direction, board);
			drawBack(PLAYER_MIN_X, colorMode);
		}

		Instructions[1]--;

		copyArr(InstructionsPlayer1, InstructionsPlayer2, Instructions, PLAYER_MIN_X);



		return true;
	}

	if (Instructions[2] > 0) //Right 
	{
		direction = 'd';
		if (checkPiece(direction, board, PLAYER_MIN_X))
		{
			deletePiece(PLAYER_MIN_X);
			movePiece(direction, board);
			drawBack(PLAYER_MIN_X, colorMode);
		}
		Instructions[2]--;
		

		copyArr(InstructionsPlayer1, InstructionsPlayer2, Instructions, PLAYER_MIN_X);

		return true;
	}

	if (Instructions[3] > 0) //Down
	{
		direction = 'x';
		p.Drop(p, board, check, PLAYER_MIN_X, colorMode);
		updatePieceInBoard(board, p.getType());
		p.updateCheck(check);
		Instructions[3]--;
		Instructions[0] = Instructions[1] = Instructions[2] = Instructions[3] = 0;
		

		copyArr(InstructionsPlayer1, InstructionsPlayer2, Instructions, PLAYER_MIN_X);

		return false;
	}


}


void Piece::getInstructions(static int Instructions[], Piece& p, int PLAYER_MIN_X, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int difficulty)
{

	//take the piece type, place it over every X axis and check every drop possibility and every rotation possibility. 
	//I want to combine the drop function and the checkpiece function.

	int bounceL, bounceR;
	Piece tempPiece = p, tempL = p, tempR = p;
	int HcounterL = 0, HcounterR = 0, MinHCounter = 18, tempMinHCounter;

	bool flagLineLeft, flagLineRight;
	float AVGstandard = p.FindMaxYAVG();
	float AVGR, AVGL;

	for (int x = 0; x < 7; x++) //new piece spawn at (6,1) //MOVE ONLY 5 X VALUVES TO EACH DIRECTION
	{//The X above would be set to 6. 5 iterations of X.
		tempL.movePieceCPU((int)GameConfig::eKeysGeneral::LEFT, board);
		tempR.movePieceCPU((int)GameConfig::eKeysGeneral::RIGHT, board);
		//Piece Tl = tempL, Tr = tempR; //an idea instead of using BOUNCE use another Temp for drop.
		for (int r = 0; r < 5; r++)
		{
			//Rotate each piece.
			//Drop each piece.
			//Document findings for 1st,2nd,3rd best moves to calculate hard, medium, and easy diff.
			//Repeat until we have our results.
			//According to Difficulty, set our array of instructions.			tempL.GENERALrotate(tempL, board, tempL.getType(), PLAYER_MIN_X);
			if (r != 0)
			{
				tempR.GENERALrotate(tempR, board, tempR.getType(), PLAYER_MIN_X);
				tempL.GENERALrotate(tempL, board, tempL.getType(), PLAYER_MIN_X);
			}
			bounceL = tempL.GENERALDrop(tempL, board, check, PLAYER_MIN_X);
			bounceR = tempR.GENERALDrop(tempR, board, check, PLAYER_MIN_X);

		/*	flagLineLeft = tempL.BestMoveCPU(Instructions, p, PLAYER_MIN_X, board, check, difficulty, HcounterL, x, r, 1);
			if (flagLineLeft && (difficulty == (int)GameConfig::Difficulty::HARD || difficulty == (int)GameConfig::Difficulty::MEDIUM))
			{
				return;
			}

			flagLineRight = tempR.BestMoveCPU(Instructions, p, PLAYER_MIN_X, board, check, difficulty, HcounterR, x, r, 2);
			if (flagLineRight && (difficulty == (int)GameConfig::Difficulty::HARD || difficulty == (int)GameConfig::Difficulty::MEDIUM))
			{
				return;
			}
			*/

			//if it is possible for either Left/Right to delete line in difficulties M/H the computer should take that move. Else, it should relay on hole+MinimumY calculations.

			tempMinHCounter = min(HcounterL, HcounterR);
			//STILL NOT SURE ABOUT THE LOGIC AROUND THIS. MIGHT GET STUCK ON A SINGLE INPUT.

			if (tempMinHCounter < MinHCounter)
			{
				MinHCounter = tempMinHCounter;
			}

			AVGL = tempL.FindMaxYAVG();
			AVGR = tempR.FindMaxYAVG();

			if (AVGstandard < AVGL)//&&(tempMinHCounter ==HcounterL))//Pick the path with the lowest Y and Least holes.
			{
				if (difficulty == (int)(GameConfig::Difficulty::EASY))
				{
					Instructions[0] = r+1;
				}
				if (difficulty == (int)(GameConfig::Difficulty::MEDIUM))
				{
					Instructions[0] = r;
				}
				if (difficulty == (int)(GameConfig::Difficulty::HARD))
				{
					Instructions[0] = r-1;
				}

				if (difficulty == (int)(GameConfig::Difficulty::EASY))
				{
					Instructions[1] = x;
				}
				if (difficulty == (int)(GameConfig::Difficulty::MEDIUM))
				{
					Instructions[1] = x;
				}
				if (difficulty == (int)(GameConfig::Difficulty::HARD))
				{
					Instructions[1] = x + 1;
				}
				
				
				Instructions[2] = 0;
				Instructions[3] = 1;
				AVGstandard = AVGL;

			}
			if (AVGstandard < AVGR)// && (tempMinHCounter == HcounterR))
			{
				if (difficulty == (int)(GameConfig::Difficulty::EASY))
				{
					Instructions[0] = r + 1;
				}
				if (difficulty == (int)(GameConfig::Difficulty::MEDIUM))
				{
					Instructions[0] = r;
				}
				if (difficulty == (int)(GameConfig::Difficulty::HARD))
				{
					Instructions[0] = r - 1;
				}

				Instructions[1] = 0;
				
				if (difficulty == (int)(GameConfig::Difficulty::EASY))
				{
					Instructions[2] = x;
				}
				if (difficulty == (int)(GameConfig::Difficulty::MEDIUM))
				{
					Instructions[2] = x;
				}
				if (difficulty == (int)(GameConfig::Difficulty::HARD))
				{
					Instructions[2] = x + 1;
				}

				Instructions[3] = 1;
				AVGstandard = AVGR;
			}


			tempL.Bounce(bounceL + 1);
			tempR.Bounce(bounceR + 1);
			//find holes, maximum possible Y, and/or deleted lines.
			//Follow this priority. 
			//
			//1. Deleted lines.
			//2. Minimum Y without leaving too many holes.
			//3. Minimum Y in general.

		}
	}

	//How did we calculate the best PATH given this algorithm?
	//--------------------------------------------------------
	//When we found a certian minimum during runtime, we also documented the amount X moved to either left or right. We also documented how many rotations occured to the piece
	//During a certian run.
	//
	//The given X value and R value when we recieved the absolute best move would indicate the amounts of moves to either left or right 
	//and the amounts of time the bot has to rotate the piece.

	return;

}

bool Piece::GENERALrotate(Piece& loc, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int type, int PLAYER_MIN_X)
{
	Piece tempo = loc;



	for (int i = 0; i < 4; i++)
	{
		tempo.piece[i].calDist(tempo.piece[1], tempo.piece[i]); //Will calculate the new temporary position.
		if (!(tempo.piece[i].checkMove(tempo.piece[i], 0, board, PLAYER_MIN_X)))
			return false;
	}//if it continued past the for-loop it means the piece can leagaly roate and so we roate.

	for (int i = 0; i < 4; i++)
	{
		piece[i].calDist(piece[1], piece[i]);
	}

	movePiece(0, board);




	return true;
}

int Piece::GENERALDrop(Piece& loc, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X)
{
	//Find point with the HIGHEST Y value (down the board). This point needs to descend as much as leagally possible (Go up in Y value).
	//Count the times the point decsended. Make all points descent the same.

	Point MaxY = loc.FindMaxY(), temp;
	temp = MaxY;
	int counter = 0, min;


	for (int i = MaxY.getY(); i < board::GAME_HEIGHT; i++) //Need to go down so the I value needs to go up.
	{
		MaxY.init(MaxY.getY() + 1, MaxY.getX());
		if (MaxY.checkMove(MaxY, 0, board, PLAYER_MIN_X)) //If piece can go down. Add to counter.
			counter++;
		else
			break;
	}//Now we have counter which tells us what is our maximum number of points we can go down. But the pieces are not all a stright line, so we need to check every other piece.

	min = counter;

	for (int p = 0; p < 4; p++)
	{
		for (int c = 0; c <= counter; c++)
		{
			temp = piece[p];
			temp.init(piece[p].getY() + c, piece[p].getX());


			if (!(temp.checkMove(temp, 0, board, PLAYER_MIN_X))) //if piece cannot move. Change counter.
			{

				min = c - 1;
			}
		}
	}//By the end of this loop we should have the amounts of moves down we need to do in order to drop the piece.

	for (int d = 0; d <= min; d++) //move the player down MIN times.
	{
		movePiece(0, board);
	}
	//Min indicates the amount of Y-values the piece moved down the board. 
	//Given the piece started at (6+x,1) we can therefore dedeuce that the piece must finish it's drop function at (6+x,1+min).
	//This saves us another itiration of FINDMAXY after the piece drops.
	return min;
}

bool Piece::BestMoveCPU(static int Instructions[], Piece& p, int PLAYER_MIN_X, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int difficulty, int& Hcounter, int currX, int currR, int LR)
{
	//When a piece enters this function it does so after it had been dropped.
	//Definition of HOLE: A hole would be an (x,y) coodrinate below a certian point of a piece which isn't the buttom of the board or is occupied by another piece.
	//in short - an empty space between pieces that would prove difficult to fill once the block is placed.

	//How do we check for holes?
	//--------------------------
	//Move to a certian point in a piece and explore the Y coordinates below it. 
	//Any vacant spots below it should be numbered as holes.
	int minimumHoles;

	bool isDElLine = this->checkDelLine(p, PLAYER_MIN_X, board, check);

	if (isDElLine == true && (difficulty == (int)GameConfig::Difficulty::HARD || difficulty == (int)GameConfig::Difficulty::MEDIUM))
	{
		//this is the best possible move.
		Instructions[0] = currR;
		switch (LR)
		{
		case 1:
			Instructions[1] = currX;
		case 2:
			Instructions[2] = currX;
		}
		Instructions[3] = 1; //Drop the piece.
		return true;
	}

	for (int i = 0; i < 4; i++)
	{
		for (int j = this->piece[i].getY(); j < board::GAME_HEIGHT; j++)
		{
			if (board[this->piece[i].getX()][this->piece[i].getY() + 1] != 0) //That means the piece below is occupied. and therefore there are no holes.
			{
				break;
			}
			else
			{
				Hcounter++;//it counts all holes created by the placing of this piece.
			}

		}
	}

	return false;
}

bool Piece::checkPiece(int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int PLAYER_MIN_X) //Conducts CHECKMOVE (a Point-class function) on all Points in a piece.
{
	for (int i = 0; i < 4; i++)
	{
		if (!(piece[i].checkMove(piece[i], direction,board, PLAYER_MIN_X)))
			return false; ////if any FALSE output. PIECE CANNOT MOVE.

	} //if even one is false. return false.
	return true;
}


void Piece::updatePieceInBoard(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int type)
{

	for (int i = 0; i < 4; i++)
	{
		piece[i].updatePointInBoard(board, type);
	}
}

void Piece::movePieceCPU(int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH])
{
	for (int i = 0; i < 4; i++)
	{
		piece[i].moveCPUX(direction, board);
	}
}


int Piece::getType()
{
	return this->type;
}

void Piece::updateCheck(int(&check)[board::GAME_HEIGHT])
{
	for (int i = 0; i < 4; i++)
	{
		check[((piece[i].getY())-1)] += 1;
	}
}



bool Piece::MAXrotate(Piece& loc, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int type, int PLAYER_MIN_X,int CorCC, bool colorMode)
{
	Piece tempo = loc;


	if (CorCC == 's' || CorCC == 'k')
	{
		for (int i = 0; i < 4; i++)
		{
			tempo.piece[i].calDist(tempo.piece[1], tempo.piece[i]); //Will calculate the new temporary position.
			if (!(tempo.piece[i].checkMove(tempo.piece[i], 0, board, PLAYER_MIN_X)))
				return false;
		}//if it continued past the for-loop it means the piece can leagaly roate and so we roate.

		for (int i = 0; i < 4; i++)
		{
			piece[i].draw(' ', GameConfig::COLORS[0], PLAYER_MIN_X);
		}

		for (int i = 0; i < 4; i++)
		{
			piece[i].calDist(piece[1], piece[i]);
		}

		for (int i = 0; i < 4; i++)
		{
			if (colorMode)
				piece[i].draw(ch, backgroundcolor, PLAYER_MIN_X);
			else
				piece[i].draw(ch, GameConfig::NO_COLORS_MODE, PLAYER_MIN_X);

		}
	}
	
	
	if (CorCC == 'w' || CorCC == 'i')
	{ 
		for (int i = 0; i < 4; i++)
		{
			tempo.piece[i].ClockCalDist(tempo.piece[1], tempo.piece[i]); //Will calculate the new temporary position.
			if (!(tempo.piece[i].checkMove(tempo.piece[i], 0, board, PLAYER_MIN_X)))
				return false;
		}//if it continued past the for-loop it means the piece can leagaly roate and so we roate.

		for (int i = 0; i < 4; i++)
		{
			piece[i].draw(' ', GameConfig::COLORS[0], PLAYER_MIN_X);
		}

		for (int i = 0; i < 4; i++)
		{
			piece[i].ClockCalDist(piece[1], piece[i]);
		}

		for (int i = 0; i < 4; i++)
		{
			if (colorMode)
				piece[i].draw(ch, backgroundcolor, PLAYER_MIN_X);
			else
				piece[i].draw(ch, GameConfig::NO_COLORS_MODE, PLAYER_MIN_X);
		}
	}

	return true;
}


bool Piece::Drop(Piece& loc, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X, bool colorMode)
{
	//Find point with the HIGHEST Y value (down the board). This point needs to descend as much as leagally possible (Go up in Y value).
	//Count the times the point decsended. Make all points descent the same.

	Point MaxY = loc.FindMaxY(), temp;
	temp = MaxY;
	int counter = 0, min;


	for (int i = MaxY.getY(); i < board::GAME_HEIGHT; i++) //Need to go down so the I value needs to go up.
	{
		MaxY.init(MaxY.getY()+1, MaxY.getX());
		if (MaxY.checkMove(MaxY, 0, board, PLAYER_MIN_X)) //If piece can go down. Add to counter.
			counter++;
		else
			break;
	}//Now we have counter which tells us what is our maximum number of points we can go down. But the pieces are not all a stright line, so we need to check every other piece.

	min = counter;

	for (int p = 0; p < 4; p++)
	{
		for (int c = 0; c <= counter; c++)
		{
			temp = piece[p];
			temp.init(piece[p].getY()+c, piece[p].getX());


			if (!(temp.checkMove(temp, 0, board, PLAYER_MIN_X))) //if piece cannot move. Change counter.
			{
				
				min = c - 1;
			}
		}
	}//By the end of this loop we should have the amounts of moves down we need to do in order to drop the piece.

	deletePiece(PLAYER_MIN_X);

	for (int d = 0; d <= min; d++) //move the player down MIN times.
	{	
				movePiece(0, board);
	}
	drawBack(PLAYER_MIN_X, colorMode);
	return true;
}

Point Piece::FindMaxY()
{

	Point res;

	res = piece[0];

	for (int i = 0; i < 4; ++i)
	{
		if (piece[i].getY() > res.getY())
		{
			res = piece[i];
		}
	}


	return res;
}

void Piece::deletePiece(int PLAYER_MIN_X)
{
	for (int i = 0; i < 4; i++)
	{
		piece[i].draw(' ', GameConfig::COLORS[0],  PLAYER_MIN_X);
	}
}

bool Piece::checkDelLine(Piece& p, int PLAYER_MIN_X, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT])
{
	//P is the new temporary piece currently being calculated by Bestmove for GPU player.

	for (int i = 0; i < 18; i++)
	{
		if (check[i] == 12)
			return true;
	}

	return false;
}

float Piece::FindMaxYAVG()
{
	float sum = 0;

	for (int i = 0; i < 4; i++)
	{
		sum = sum + piece[i].getY();
	}
	//sum = sum / 4;

	return sum;
}

void Piece::Bounce(int bounce)
{
	for (int i = 0; i < 4; i++)
	{
		int temp = piece[i].getY();
		piece[i].setY(temp - bounce);
	}
}

void Piece::movePiece(int direction, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH])
{
	for (int i = 0; i < 4; i++)
	{
		piece[i].move(direction, board);
	}
}
void Piece::drawBack(int PLAYER_MIN_X, bool colorMode)
{
	if(colorMode)
	{
		for (int i = 0; i < 4; i++)
		{
			piece[i].draw(ch, backgroundcolor, PLAYER_MIN_X);
		}
	}
	
	else
	{
		for (int i = 0; i < 4; i++)
		{
			piece[i].draw('*', GameConfig::NO_COLORS_MODE, PLAYER_MIN_X);
		}
	}
}

void Piece::bombExplosion(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int PLAYER_MIN_X, bool colorMode)
{
	int col = piece[0].getX()-1;
	int row = piece[0].getY()-1;

	for (int i = row - 4; i <= row + 4; ++i) 
	{
		for (int j = col - 4; j <= col + 4; ++j) 
		{
			
			if (((i > 0) && (i < 18)) && ((j > 0) && (j < 12)))
				board[i][j] = 0;
		}
	}

}

void Piece::copyArr(int InstructionsPlayer1[], int InstructionsPlayer2[], int Instructions[], int PLAYER_MIN_X)
{


	if (PLAYER_MIN_X == GameConfig::MIN_X_PLAYER_1)
	{
		for (int i = 0; i < 4; ++i)
		{
			InstructionsPlayer1[i] = Instructions[i];
		}
	}

	else
	{
		for (int i = 0; i < 4; ++i)
		{
			InstructionsPlayer2[i] = Instructions[i];
		}

	}


}