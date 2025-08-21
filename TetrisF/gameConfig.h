#include <Windows.h>

#ifndef __GAME_CONFIG_H
#define __GAME_CONFIG_H

class GameConfig
{
public:

	//Players keys
	enum class eKeysPlayer1 { LEFT = 'a', RIGHT = 'd', ROTATE_CLOCKWISE = 's', ROTATE_COUNTERCLOCKWISE = 'w', DROP = 'x', ESC = 27 }; //S IS DOWN not clockwise. ONLY W ROTATES.
	enum class eKeysPlayer2 { LEFT = 'j', RIGHT = 'l', ROTATE_CLOCKWISE = 'k', ROTATE_COUNTERCLOCKWISE = 'i', DROP = 'm', ESC = 27 }; 
	enum class eKeysGeneral { LEFT = '4', RIGHT = '6', ROTATE_CLOCKWISE = '8', ROTATE_COUNTERCLOCKWISE = '2', DROP = '0', ESC = 27 };
	
	enum class Difficulty { HARD, MEDIUM, EASY };


	//Starting point of the players board
	static constexpr int MIN_X_PLAYER_1 = 5; 
	static constexpr int MIN_X_PLAYER_2 = 25;

	//color set
	static const int COLORS[];
	static const int NO_COLORS_MODE = FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED;
};
#endif

