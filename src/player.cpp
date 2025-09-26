#include "player.h"

Player::Player(const std::string& name_)
{
    mName =name_;
    mState = PlayerState::IDLE;
    mFirstTurn = true;
}

Player::~Player()
{

}

void Player::Reset()
{
    mHand.clear();
}

uint8_t Player::CalculateValue()
{
    uint8_t value = 0;
    std::vector<Card*> aces;
    for(auto card : mHand)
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
    uint8_t value = CalculateValue();
    if( value > 16){
        mState = PlayerState::STAND; 
    } else 
    {
        mState = PlayerState::HIT;
    }
    
}


void Player::GiveCard(Card* card)
{
    if(card == NULL)
    {        
        return;
    }
    mHand.push_back(card);
}