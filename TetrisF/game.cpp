
#include <cstdlib>  //for random function
#include <ctime>    //for random function
#include <iostream>
using namespace std;

#include "game.h"
#include "player.h"
#include <iostream>
#include <Windows.h>
#include <conio.h>



void game::runGame(bool colorMode, int gameMode,int level) // gameMode: 1- H vs H, 2- H vs C, 3- C vs C 
{
	srand(time(0));

	player* player1;
	player* player2;


	if (gameMode == 1) // Human vs Human
	{ 

		player1 = new HumanPlayer(GameConfig::MIN_X_PLAYER_1);
		player2 = new HumanPlayer(GameConfig::MIN_X_PLAYER_2);
	}


	else if (gameMode == 2) // Human vs Computer
	{ 
		player1 = new HumanPlayer(GameConfig::MIN_X_PLAYER_1);
		player2 = new ComputerPlayer(GameConfig::MIN_X_PLAYER_2);
	}


	else // Computer vs Computer 
	{ 

		player1 = new ComputerPlayer(GameConfig::MIN_X_PLAYER_1);
		player2 = new ComputerPlayer(GameConfig::MIN_X_PLAYER_2);
	}

	run(*player1, *player2, colorMode,level);

	// Clean up memory
	delete player1;
	delete player2;

}



void game::run(player& player1, player& player2, bool colorMode,int level)
{

	board boardPlayer1 = player1.getBoard();
	board boardPlayer2 = player2.getBoard();


	//first pieces to each player
	Piece p1 = newPieceToBoard(boardPlayer1.BOARD, boardPlayer1.CHECK, GameConfig::MIN_X_PLAYER_1, colorMode);
	Piece p2 = newPieceToBoard(boardPlayer2.BOARD, boardPlayer2.CHECK, GameConfig::MIN_X_PLAYER_2, colorMode);


	bool b1 = true, b2 = true;  //to check when we need new piece to each player


	//the game runs until one of the players wins
	while ((!checkIfEnd(boardPlayer1.BOARD)) && (!checkIfEnd(boardPlayer2.BOARD)))
	{

		boardPlayer1 = player1.getBoard();
		boardPlayer2 = player2.getBoard();

		int keyPressed = 0; //Reset keyPressed so the piece wouldnt get stuck on the border!
		
		if (_kbhit())//Wait for player input.
		{

			keyPressed = _getch();

			if ((keyPressed == (int)GameConfig::eKeysPlayer1::ESC) || (keyPressed == (int)GameConfig::eKeysPlayer2::ESC))//Pause game if player pressed ESC
			{
				menu(false);

				system("cls"); //Clear screen
				
				printBoardAfterPause(boardPlayer1, GameConfig::MIN_X_PLAYER_1, colorMode);
				printBoardAfterPause(boardPlayer2, GameConfig::MIN_X_PLAYER_2, colorMode);

			}
		}

		b2 = player2.makeMove(p2, keyPressed, colorMode, level);
		b1 = player1.makeMove(p1, keyPressed, colorMode, level);


		if (b1 == false) //new piece to board for player 1
		{

			//if its a BOMB
			if (p1.getType() == 7)
			{
				 bombExplosion(p1, player1, player2, GameConfig::MIN_X_PLAYER_1, colorMode);
				 boardPlayer1 = player1.getBoard();
			}

			p1 = newPieceToBoard(boardPlayer1.BOARD, boardPlayer1.CHECK, GameConfig::MIN_X_PLAYER_1, colorMode);
			boardPlayer1.updateScore(GameConfig::MIN_X_PLAYER_1, 4);
			b1 = true;
		}

		if (b2 == false) //new piece to board for player 2
		{

			//if its a BOMB
			if (p2.getType() == 7)
			{
				 bombExplosion(p2, player1, player2, GameConfig::MIN_X_PLAYER_2, colorMode);
				 boardPlayer2 = player2.getBoard();

			}

			p2 = newPieceToBoard(boardPlayer2.BOARD, boardPlayer2.CHECK, GameConfig::MIN_X_PLAYER_2, colorMode);
			boardPlayer2.updateScore(GameConfig::MIN_X_PLAYER_2, 4);
			b2 = true;
		}

		//check full rows and delete if necessary
		checkRows(boardPlayer1.CHECK, boardPlayer1.BOARD, GameConfig::MIN_X_PLAYER_1, colorMode);
		checkRows(boardPlayer2.CHECK, boardPlayer2.BOARD, GameConfig::MIN_X_PLAYER_2, colorMode);

		//check if one of the players wins
		if (checkIfEnd(boardPlayer1.BOARD) && checkIfEnd(boardPlayer2.BOARD)) //If they both lost at the same time, we will check the scores 
		{
			if (boardPlayer1.score > boardPlayer2.score) //player 1 wins
			{
				winnerMessage(GameConfig::MIN_X_PLAYER_1);
				break;
			}
			else if (boardPlayer2.score > boardPlayer1.score) //player 2 wins
			{
				winnerMessage(GameConfig::MIN_X_PLAYER_2);
				break;
			}
			else //DRAW!!!
			{
				winnerMessage(0);
				break;
			}
		}

		if (checkIfEnd(boardPlayer1.BOARD)) //If player 2 lost - player 1 wins - end game;
		{
			winnerMessage(GameConfig::MIN_X_PLAYER_2);
			break;
		}
		if (checkIfEnd(boardPlayer2.BOARD)) //If player 1 lost - player 2 wins - end game;
		{
			winnerMessage(GameConfig::MIN_X_PLAYER_1);
			break;
		}

	}

}


//Bomb Explosion
void game::bombExplosion(Piece& p,player& p1, player& p2, int PLAYER_MIN_X, bool colorMode)
{

	board boardPlayer1 = p1.getBoard();
	board boardPlayer2 = p2.getBoard();



	if (PLAYER_MIN_X == GameConfig::MIN_X_PLAYER_1)
	{
		p.bombExplosion(boardPlayer1.BOARD, PLAYER_MIN_X, colorMode);
		p1.setBoard(boardPlayer1);

	}

	else
	{
		p.bombExplosion(boardPlayer2.BOARD, PLAYER_MIN_X, colorMode);
		p2.setBoard(boardPlayer1);

	}
	
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), GameConfig::COLORS[0]);

	system("cls"); //Clear screen
	
	printBoardAfterPause(boardPlayer1, GameConfig::MIN_X_PLAYER_1, colorMode);

	printBoardAfterPause(boardPlayer2, GameConfig::MIN_X_PLAYER_2, colorMode);

}


//create new piece to board
Piece game::newPieceToBoard(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT],int PLAYER_MIN_X, bool colorMode)
{
	Piece p;
	Point middlepoint;
	middlepoint.init(1, 6);

	int shape;
	shape = (rand() % 7);//Randomi

    //BOMB - chances for a bomb to appear are 5% per each new shape
	int random = rand() % 100;
	if (random <= 5)
	{
		// Place a bomb block instead of a regular shape
		p.init(middlepoint, '*', 7, PLAYER_MIN_X);
	}

	else
	{ 
		p.init(middlepoint, ' ', shape, PLAYER_MIN_X);
	}

	p.drawBack(PLAYER_MIN_X,  colorMode); //Draw the piece to board.

	return p;
}


bool game::checkIfEnd(int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH])
{

	for (int i = 0; i < board::GAME_WIDTH; i++)  //Check if there's a piece at the top edge of the board
	{
		if (board[0][i] != 0)
			return true;
	}

	return false;
}


bool game::checkRows(int(&check)[board::GAME_HEIGHT], int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH],int PLAYER_MIN_X,bool colorMode)
{

	for (int i = 0; i < board::GAME_HEIGHT; i++)
	{

		if (check[i] == 12) //If the array check as any cells which equal to exactly 12, the fucntion will delete the line Y=i.
		{
		
			deleteRow(i, board, check, PLAYER_MIN_X,colorMode);
			i=0;//check the array:check again to find any other possible lines that need to be deleted.
		}
			
	}
	return true;
}

void game::deleteRow(int row, int(&board)[board::GAME_HEIGHT][board::GAME_WIDTH], int(&check)[board::GAME_HEIGHT], int PLAYER_MIN_X, bool colorMode)
{
	Point temp, pnew;

	for (int x = 1; x <= board::GAME_WIDTH; x++) //Delete the current full line.
	{
		temp.init(row+1,x);
		temp.draw(' ', GameConfig::COLORS[0], PLAYER_MIN_X);
		board[row][x-1] = 0;
	}

	for (int y = 0; y < board::GAME_HEIGHT; y++) //Zero out the check array so we could more easily update it later.
	{
		check[y] = 0; //zero check to reset;
	}

	for (int i = row+1; i > 2; i--) //Above the line i, copy each row to the one below it. Continuing the game smoothly.
	{
		for (int j = 1; j <= board::GAME_WIDTH; j++)
		{

			temp.init(i, j); 
			pnew.init(i-1, j); 
			
			board[i-1][j-1] = board[i-2][j-1]; 
			

			pnew.draw(' ', GameConfig::COLORS[0], PLAYER_MIN_X);

			if (colorMode)
				temp.draw(' ', GameConfig::COLORS[board[i - 1][j - 1]], PLAYER_MIN_X);
			else
			{
				temp.draw(' ', GameConfig::COLORS[1], PLAYER_MIN_X);
			}
			
			if (board[i - 1][j - 1] != 0)
			{
				check[i - 1] = check[i - 1]+1;
			}

		}
	}
}


void game::menu(bool newGame)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), GameConfig::COLORS[0]);

	system("cls");
	cout << endl;

	// Display menu options
	cout << "-------------------------------------------------" << endl;
	cout << "|  Tetris Game Menu:                            |" << endl;
	cout << "|                                               |" << endl;
	cout << "|  (1) Start a new game - Human vs Human        |" << endl;
	cout << "|  (2) Start a new game - Human vs Computer     |" << endl;
	cout << "|  (3) Start a new game - Computer vs Computer  |" << endl;


	if (!newGame)
		cout << "|  (4) continue a paused game                   |" << endl;


	//cout << "|  (7) New game with no color mode              |" << endl;

	cout << "|  (8) Present Instructions and keys            |" << endl;
	cout << "|  (9) EXIT                                     |" << endl;
	cout << "-------------------------------------------------" << endl << endl;

	// Get user input
	cout << "Enter your choice: ";
	int choice;
	cin >> choice;


	// Display intructions
	if (choice == 8)
	{
		system("cls");
		cout << endl;

		cout << "               Use the following keys to play:               " << endl;
		cout << "-------------------------------------------------------------" << endl;
		cout << "|                          |  Left Player  |  Right Player  |" << endl;
		cout << "-------------------------------------------------------------" << endl;
		cout << "| LEFT                     |     a or A    |     j or J     |" << endl;
		cout << "| RIGHT                    |     d or D    |     l or L     |" << endl;
		cout << "| ROTATE clockwise         |     s or S    |     k or K     |" << endl;
		cout << "| ROTATE counterclockwise  |     w or W    |     i or I     |" << endl;
		cout << "| DROP                     |     x or X    |     m or M     |" << endl;
		cout << "-------------------------------------------------------------" << endl << endl;

		cout << "Press 1 to return to the menu:  ";

		cin >> choice;

		if (choice == 1)
			menu(newGame);
	}

	else if (choice == 9) //Exit game option.
	{
		system("cls");
		cout << endl << endl << endl << "           BYE  BYE  :(  " << endl << endl << endl;
	}


	else if (choice == 1)//Game with colors.
	{
		system("cls");
		cout << endl;
		cout << "-------------------------------------------------" << endl;
		cout << "|  Do you want to play with colors?             |" << endl;
		cout << "|                                               |" << endl;
		cout << "|  1 - YES                                      |" << endl;
		cout << "|  2 - NO                                       |" << endl;
		cout << "-------------------------------------------------" << endl;

		cout << "Enter your choice: ";
		int choice;
		cin >> choice;

		system("cls");

		if (choice == 1)
		{
			runGame(true, 1);
		}
		
		else
		{
			runGame(false, 1);
		}
	}
	

	else if (choice == 2)
	{
		system("cls");
		cout << endl;
		cout << "-------------------------------------------------" << endl;
		cout << "|  Choose a game level:                         |" << endl;
		cout << "|                                               |" << endl;
		cout << "|  1 - BEST                                     |" << endl;
		cout << "|  2 - GOOD                                     |" << endl;
		cout << "|  3 - NOVICE                                   |" << endl;
		cout << "-------------------------------------------------" << endl;
		cout << endl;
		cout << "Enter your choice: ";
		int level;
		cin >> level;
		level = level - 1;


		system("cls");
		cout << endl;
		cout << "-------------------------------------------------" << endl;
		cout << "|  Do you want to play with colors?             |" << endl;
		cout << "|                                               |" << endl;
		cout << "|  1 - YES                                      |" << endl;
		cout << "|  2 - NO                                       |" << endl;
		cout << "-------------------------------------------------" << endl;

		cout << "Enter your choice: ";
		int color;
		cin >> color;

		system("cls");

		if (color == 1)
		{
			runGame(true, 2,level);
		}

		else
		{
			runGame(false, 2,level);
		}
	}

	else if (choice == 3)
	{
		system("cls");
		cout << endl;
		cout << "-------------------------------------------------" << endl;
		cout << "|  Do you want to play with colors?             |" << endl;
		cout << "|                                               |" << endl;
		cout << "|  1 - YES                                      |" << endl;
		cout << "|  2 - NO                                       |" << endl;
		cout << "-------------------------------------------------" << endl;

		cout << "Enter your choice: ";
		int choice;
		cin >> choice;

		system("cls");

		if (choice == 1)
		{
			runGame(true, 3);
		}

		else
		{
			runGame(false, 3);
		}
	}
	
	else if (choice == 4) //Keep the game running after player presses PAUSE. Also allows them the continue the game.
	{

		return;

	}
	else
		menu(newGame);
}

void game::printBoardAfterPause(board& b, int PLAYER_MIN_X,bool colorMode)
{
	b.printEmptyBoard(PLAYER_MIN_X);

	Point temp;

	for (int i = 1; i <=board::GAME_HEIGHT; i++) //update board
	{
		for (int j = 1; j <= board::GAME_WIDTH; j++)
		{
			if (b.BOARD[i - 1][j - 1] != 0)
			{
				temp.init(i, j);

				if (colorMode)
				{
					temp.draw(' ', GameConfig::COLORS[b.BOARD[i - 1][j - 1]], PLAYER_MIN_X);
				}
				else
				{
					temp.draw('*', GameConfig::NO_COLORS_MODE, PLAYER_MIN_X);
				}

			}
		}
	}
	b.updateScore(PLAYER_MIN_X);
}

//winner message
void game::winnerMessage(int PLAYER_MIN_X)
{
	system("cls");

	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), GameConfig::COLORS[0]);


	cout << "-----------------------------------------" << endl;
	cout << "|                                       |" << endl;
	cout << "|            THE WINNER IS              |" << endl;
	cout << "|                                       |" << endl;

	if (PLAYER_MIN_X == GameConfig::MIN_X_PLAYER_1)
	{
		cout << "|               PLAYAR 1                |" << endl;
	}
	else if (PLAYER_MIN_X == GameConfig::MIN_X_PLAYER_2)
	{
		cout << "|               PLAYAR 2                |" << endl;

	}
	else
	{
		cout << "|        NO ONE !! IT'S A DRAW!!        |" << endl;

	}
	cout << "|                                       |" << endl;
	cout << "-----------------------------------------" << endl << endl << endl;

	cout << "press any key for the menu  ";

	int keyPressed = 0; 

	keyPressed = _getch();

	if (keyPressed != 0)

		menu(true);

}
