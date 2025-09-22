#ifndef _PLAYER_H_
#define _PLAYER_H_
#include "globals.h"
#include "deck.h"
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
    void GiveCard(const Card& card);

    inline const std::string& Name() {return name;}

private:
    std::vector<Card> hand;
    std::string name;

};

#endif //_PLAYER_H_