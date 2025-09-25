#ifndef _PLAYER_H_
#define _PLAYER_H_
#include "globals.h"
#include "deck.h"

enum PlayerStatus
{
    IDLE,
    HIT,
    STAND,
    BUST
};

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

    void DealerTurn();

    inline const std::string& Name() {return name;}
    inline const std::vector<Card*> Hand() { return hand;}
    PlayerStatus status;

    bool first_turn = true;
private:
    std::vector<Card*> hand;
    std::string name;
    

};

#endif //_PLAYER_H_