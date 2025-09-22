#ifndef _BLACKJACK_H_
#define _BLACKJACK_H_
#include "globals.h"
#include "deck.h"

class Game
{
protected:
    Game();
    ~Game();

    static Game* instance;
    
public:
    Game(Game &other) = delete;
    void operator=(const Game &) = delete;
    static Game* GetInstance();
    static int Shutdown();

    int Run();

private:
    bool is_running;
    Deck* deck;

};




#endif //_BLACKJACK_H_