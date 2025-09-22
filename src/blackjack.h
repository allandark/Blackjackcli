#ifndef _BLACKJACK_H_
#define _BLACKJACK_H_
#include "globals.h"
#include "deck.h"
#include "player.h"
#include <curses.h>

// TODO: use
struct GameConfig
{
    uint8_t n_players;
    uint8_t n_decks;
    float cut_pct;
};

enum GameState
{
    MainMenu = 0,
    Ingame,
    Postgame
};

class Game
{
protected:
    Game();
    ~Game();

    static Game* instance;
    
public:
    // Singleton
    Game(Game &other) = delete;
    void operator=(const Game &) = delete;
    static Game* GetInstance();
    static int Shutdown();

    // Application layer
    int16_t LoadConfig(); // TODO: create game config
    int16_t Run();

    // TEMP:
    void TestDeck();


    // Game Layer
    void HandleInput();

    void HandleState();
    void StateMainMenu();
    void StateInGame();
    void StatePostGame();

    // InGame
    void TransitionToInGame();
    void TransitionToPostGame();

    void SetConfig(const GameConfig& conf);

    void Draw();

private:
    bool is_running;
    Deck* deck;

    GameState state;

    GameConfig config;
    int selected_choice;

    std::vector<Player*> players;
    Player* dealer;

};




#endif //_BLACKJACK_H_