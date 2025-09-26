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

    /// @brief Singleton instance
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

    /// @brief The main game loop.
    /// @return Non zero if an error occurred.
    int16_t Run();

    /// @brief Switch state
    /// @param state game state
    void TransitionTo(GameState * state);

    /// @brief Switch state
    /// @param state user state
    void TransitionTo(UserState * state);
    

    // Blackjack methods
    
    /// @brief Proceeds to next turn
    /// @param player pointer to the player to perform next turn
    void NextTurn(Player* player);

    /// @brief Deals card to player
    /// @param player pointer to pointer of player
    void Turn(Player** player);

    /// @brief Reinitialize the ingame state 
    void SetupGame();
    
    /// @brief Check whether player cards exceed 21 
    /// @param player 
    /// @return true if bust
    bool CheckForBust(Player* player);

    /// @brief Determines whether the player or dealer wins the game
    /// @return Pointer to the winner
    Player * FindWinner();

    /// @brief Sets the configuration for the game
    /// @param conf config struct
    void SetConfig(const GameConfig& conf);

    /// @brief Signal application to shutdown gracefully
    void SignalShutdown();
   
 public:
    // GUI
    int mSelectedChoice, mMainMenuSelection; // choices
    GuiManager * mGuiManager;
    // Ingame
    std::vector<Player*> mPlayers;
    Player* mDealer;    
    Deck* mDeck;
    // State
    UserState* mUserState;
    GameState* mGameState;





 private:
    bool mIsRunning;
    

    GameConfig config;
    
    int NO_CHOICE = -1;

};


#endif // SRC_BLACKJACK_H_  // NOLINT
