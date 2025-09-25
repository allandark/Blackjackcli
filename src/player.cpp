#include "player.h"

Player::Player(const std::string& name_)
{
    name =name_;
    status = PlayerStatus::IDLE;
}
Player::~Player()
{

}


void Player::Reset()
{
    hand.clear();
}

uint8_t Player::CalculateValue()
{
    uint8_t value = 0;
    std::vector<Card*> aces;
    for(auto card : hand)
    {
        if(card->value == "A"){
            aces.push_back(card);
        }
        else 
        {
            value += Deck::GetCardValue( card->value);
        }        
    }
    if(aces.size() > 0)
    {
        for( auto ace : aces)
        {
            // TODO: make smarter
            if((value + 11) > 21)
            {
                value += 1;
            }
            else 
            {
                value += 11;
            }
        }
    }
    return value;
}

void Player::DealerTurn()
{
    // TODO make smarter
    status = PlayerStatus::STAND; 
}


void Player::GiveCard(Card* card)
{
    if(card == NULL)
    {
        std::cout << "Warning Null card received"<< std::endl;
        return;
    }
    hand.push_back(card);
    //std::cout << name << " received: " << card->ToString() << std::endl;
}