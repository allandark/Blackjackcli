#ifndef _BLACKJACK_H_
#define _BLACKJACK_H_

#include <curses.h>
#include <queue>

#include "globals.h"
#include "deck.h"
#include "player.h"
#include "gui.h"
#include "state.h"




struct GameConfig
{
    uint8_t n_players;  // Players in game (Allways 1)
    uint8_t n_decks;    // Amount of decks used
    float cut_pct;      // How big a percentage that should be cut from the deck(s) 
};


/// @brief Top level class handling application layer, game logic. Implemented as singleton.
class Game
{
 protected:
    Game();
    ~Game();

    static Game* instance;

 public:
    // Singleton Creation
    Game(const Game &other) = delete;
    void operator=(const Game &) = delete;
    static Game* GetInstance();
    static int Shutdown();

    // Game layer
    
    /// @brief Loads config struct
    int16_t LoadConfig();

    
    int16_t Run();


    void TransitionTo(GameState * state);
    void TransitionTo(UserState * state);
    

    // Game Layer
    
    void NextTurn(Player* player);
    void Turn(Player** player);
    void SetupGame();
    
    bool CheckForBust(Player* player);
    Player * FindWinner();


    void SetConfig(const GameConfig& conf);


    void SignalShutdown();
   

    // GUI
    void Draw();

        // TEMP:
    void TestDeck();

 public:
    int mSelectedChoice, mMainMenuSelection;
    
        // Ingame
    std::vector<Player*> mPlayers;
    Player* mDealer;    
    Deck* mDeck;

    UserState* mUserState;
    GameState* mGameState;
    // GUI
    GuiManager * mGuiManager;




 private:
    bool mIsRunning;
    

    GameConfig config;
    
    int NO_CHOICE = -1;

};


#endif // SRC_BLACKJACK_H_  // NOLINT
