#ifndef _PLAYER_H_
#define _PLAYER_H_
#include "globals.h"
#include "deck.h"
#include "state.h"

/// @brief The state a player can have
enum PlayerState
{
    IDLE,
    HIT,
    STAND,
    BUST
};

/// @brief Class for encapsulating player functionality
class Player
{
public:
    Player(const std::string& name_);
    ~Player();

    /// @brief Clears the player hand
    void Reset();

    /// @brief Calculates the best value of the cards in hand
    /// @return integer value of the score
    uint8_t CalculateValue();

    /// @brief Gives card to player
    /// @param card 
    void GiveCard( Card* card);

    /// @brief Determines whether the dealer will stand or hit
    void DealerTurn();

    /// @brief Get player name
    /// @return string
    inline const std::string& Name() {return mName;}
    /// @brief Get player hand
    /// @return Vector of card references
    inline const std::vector<Card*> Hand() { return mHand;}
    
    
    PlayerState mState;
    bool mFirstTurn = true;
    
private:
    std::vector<Card*> mHand;
    std::string mName;
    
    
    

};

#endif //_PLAYER_H_