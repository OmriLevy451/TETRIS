#pragma once

#include "piece.h"
#include "gameConfig.h"


class player
{
private :

   

public:
    board BoardSet;
    int MIN_X_PLAYER;
   
    player() : MIN_X_PLAYER(0) {
        BoardSet.initBoard(0);
    }
    player(int MinXPlayer) : MIN_X_PLAYER(MinXPlayer) {
        BoardSet.initBoard(MinXPlayer);
    }
    virtual bool makeMove(Piece& p, int keyPressed, bool colorMode, int level);

    board getBoard();
    void setBoard(board b);

};



class HumanPlayer : public player {
public:

    HumanPlayer(int MinXPlayer) : player(MinXPlayer) {}
    bool makeMove(Piece& p,int keyPressed,bool colorMode, int level) override;
};



class ComputerPlayer : public player {
private:
    int level;

public:

    ComputerPlayer(int MinXPlayer) : player(MinXPlayer), level(0) {}
    bool makeMove(Piece& p, int keyPressed,bool colorMode, int level) override;

};