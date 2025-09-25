#ifndef _BLACKJACK_H_
#define _BLACKJACK_H_

#include <curses.h>
#include <queue>

#include "globals.h"
#include "deck.h"
#include "player.h"
#include "gui.h"
#include "state.h"



// TODO: use  // NOLINT
struct GameConfig
{
    uint8_t n_players;
    uint8_t n_decks;
    float cut_pct;
};



class Game
{
 protected:
    Game();
    ~Game();

    static Game* instance;

 public:
    // Singleton
    Game(const Game &other) = delete;
    void operator=(const Game &) = delete;
    static Game* GetInstance();
    static int Shutdown();

    // Game layer
    // TODO: create game config // NOLINT
    int16_t LoadConfig();
    int16_t Run();


    void TransitionTo(GameState * state);
    void TransitionTo(UserState * state);
    

    // Game Layer
    void HandleInput();

    void UserStateHandler();
    void MainMenuHandler();

    void NextTurn();
    void SetupGame();
    void Turn();
    bool CheckForBust(Player* player);
    Player * FindWinner();

    // InGame
    void TransitionToInGame(); 
    void TransitionToMainMenu();

    void SetConfig(const GameConfig& conf);


    
   

    // GUI
    void Draw();

        // TEMP:
    void TestDeck();

 public:
    int mSelectedChoice;
        // Ingame
    std::vector<Player*> mPlayers;
    Player* mDealer, *mCurrentPlayer;
    std::queue<Player*> mTurnQueue;
    
    // GUI
    GuiManager * mGuiManager;


 private:
    bool mIsRunning;
    Deck* mDeck;

    UserState* mUserState;
    GameState* mGameState;

    GameConfig config;
    
    int NO_CHOICE = -1;





    // UserState user_state = UserState::Idle;
};


#endif // SRC_BLACKJACK_H_  // NOLINT
