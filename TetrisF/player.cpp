#include "player.h"

#include <cstdlib>  //for random function
#include <ctime>    //for random function
#include <iostream>
using namespace std;

#include <iostream>
#include <Windows.h>
#include <conio.h>





bool player::makeMove(Piece& p, int keyPressed,bool colorMode,int level)
{
    return true;
    

}

bool HumanPlayer::makeMove(Piece& p, int keyPressed,bool colorMode, int level)
{
    
    bool end = true;

    if (MIN_X_PLAYER == GameConfig::MIN_X_PLAYER_1) //Decide to whom the pressed key belogs to and move accordingly.
    {
        end = p.moveP1(p, keyPressed, BoardSet.BOARD, BoardSet.CHECK, GameConfig::MIN_X_PLAYER_1, colorMode);
    }

    else
    {
        end = p.moveP2(p, keyPressed, BoardSet.BOARD, BoardSet.CHECK, GameConfig::MIN_X_PLAYER_2, colorMode);
    }


    Sleep(180);

    return end;


}


bool ComputerPlayer::makeMove(Piece& p, int keyPressed, bool colorMode, int level)
{

	bool end = true;

    if (MIN_X_PLAYER == GameConfig::MIN_X_PLAYER_1) //Decide to whom the pressed key belogs to and move accordingly.
    {
        end = p.moveCPU(p, BoardSet.BOARD, BoardSet.CHECK, GameConfig::MIN_X_PLAYER_1, colorMode, level);
    }

    else   
    {
        end = p.moveCPU(p, BoardSet.BOARD, BoardSet.CHECK, GameConfig::MIN_X_PLAYER_2, colorMode, level);
    }

    Sleep(200);

    return end;

}



board player::getBoard()
{
    return BoardSet;
}




void player::setBoard(board b)
{

    for (int i = 1; i <= board::GAME_HEIGHT; i++) //update board
    {
        for (int j = 1; j <= board::GAME_WIDTH; j++)
        {

            this->BoardSet.BOARD[i - 1][j - 1] = b.BOARD[i - 1][j - 1];
        }
    }

}



