#include "state.h"

#include "blackjack.h"


void BaseState::set_context(Game * game)
{
    this->mGame = game;
}


void MainMenuState::Update()
{

}

void InGameState::Update()
{
    mGame->UserStateHandler();
}

void PostState::Update()
{
    
}




void IdleState::Update()
{
    switch (mGame->mSelectedChoice)
    {
        case 'h':
            mGame->mCurrentPlayer->status = PlayerStatus::HIT;
            mGame->TransitionTo(new WaitingState);
            break;
        case 's':
            mGame->mCurrentPlayer->status = PlayerStatus::STAND;
            mGame->TransitionTo(new WaitingState);
            break;
    }

}


void WaitingState::Update()
{
    auto current_player = mGame->mCurrentPlayer;
    if(current_player->status == PlayerStatus::HIT &&
            current_player->Name() != "Dealer")
        {
            mGame->Turn();
            if(mGame->CheckForBust(current_player))
            {
                current_player->status = PlayerStatus::BUST;                
            }
            mGame->mGuiManager->PlayerHand(current_player->Hand());
        }
        
        current_player = mGame->mTurnQueue.front();
        mGame->mTurnQueue.pop();    
        if(current_player->Name() == "Dealer")
        {
            if( current_player->status == PlayerStatus::HIT ||
                current_player->status == PlayerStatus::IDLE)
            {
                mGame->Turn();
                current_player->DealerTurn();
                if(mGame->CheckForBust(current_player))
                {
                    current_player->status = PlayerStatus::BUST;                
                }
                mGame->mGuiManager->DealerHand(current_player->Hand());
            }

            // Check if game is done
            if((mGame->mPlayers[0]->status == PlayerStatus::BUST || 
                mGame->mPlayers[0]->status == PlayerStatus::STAND) &&
                (mGame->mDealer->status == PlayerStatus::BUST || 
                mGame->mDealer->status == PlayerStatus::STAND))
            {
                mGame->mGuiManager->RevealDealerHand(mGame->mDealer->Hand());
                Player* winner =  mGame->FindWinner();
                mGame->mGuiManager->Print(std::format("{} won the game",winner->Name()));
                mGame->TransitionTo(new PostState);
            }
            else 
            {
                mGame->NextTurn();
            }
   
        }
        mGame->TransitionTo(new IdleState);
        
}


